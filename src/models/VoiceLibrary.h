#pragma once

#include "engine/AudioRecorder.h"
#include "engine/ChatterboxTts.h"
#include "engine/QwenTts.h"

#include <QAbstractListModel>
#include <QDateTime>
#include <QString>
#include <QUrl>
#include <QTimer>

#include <optional>
#include <vector>

class AppController;
class TtsController;

// One voice, prepared for whichever of the two engines is speaking; the other part stays empty.
struct SpeechVoice
{
    drift::VoiceConditioning expressive; // Chatterbox
    drift::QwenVoice natural;            // Qwen3-TTS
};

// Cloned voices for Chatterbox: a built-in "Default" plus one folder per voice under
// <AppDataLocation>/voices/<uuid>/ holding voice.json, reference.flac (24 kHz mono) and
// conditioning.bin. The conditioning is a cache of the speech encoder's output; the reference is
// what is authoritative, so a model update re-encodes it. Reached from QML as EditorState.voices.
//
// The ready voices of the «voces.ia» extra (0.30, as CapCut's catalogue) come after Default, as
// built-in ones ("pack-<folder>"): their reference and sample are the extra's, their conditioning
// is cached under voices/_pack-<folder>.
class VoiceLibrary : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(bool recording READ recording NOTIFY recordingChanged)
    Q_PROPERTY(double recordingSeconds READ recordingSeconds NOTIFY recordingSecondsChanged)
    Q_PROPERTY(double level READ level NOTIFY levelChanged)
    Q_PROPERTY(bool encoding READ encoding NOTIFY encodingChanged)
    // Cloning a voice as it goes (0.30): how far, what it is doing, and cancelEncoding().
    Q_PROPERTY(double encodeProgress READ encodeProgress NOTIFY encodeProgressChanged)
    Q_PROPERTY(QString encodeStatus READ encodeStatus NOTIFY encodeProgressChanged)

    // A voice made up from a description (0.43): proposals to hear, one by one as they are ready
    // ([{url, seconds}]), and the one kept becomes a voice like a cloned one.
    Q_PROPERTY(bool designing READ designing NOTIFY designChanged)
    Q_PROPERTY(double designProgress READ designProgress NOTIFY designChanged)
    Q_PROPERTY(QString designStatus READ designStatus NOTIFY designChanged)
    Q_PROPERTY(QVariantList proposals READ proposals NOTIFY designChanged)

public:
    static constexpr int kProposals = 3;

    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        BuiltInRole,
        SourceRole,
        CreatedRole,
        GenderRole, // "f", "m" or "" (the user's own voices)
        StyleRole,  // narration, young, deep, lively, soft, mature; "" for the user's
        PhotoRole,  // a ready voice's portrait (a made-up person, as CapCut shows one), or empty
    };

    static constexpr double kMinReferenceSeconds = 3.0;
    static constexpr double kMaxReferenceSeconds = 20.0;

    VoiceLibrary(AppController *app, TtsController *tts, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool recording() const { return m_recorder.isRecording(); }
    double recordingSeconds() const { return m_recorder.recordedSeconds(); }
    double level() const { return m_recorder.audioLevel(); }
    bool encoding() const { return m_encoding; }

    // [inSeconds, outSeconds) of any audio or video file; a longer range keeps its first 20 s.
    Q_INVOKABLE void addFromMedia(const QString &path, double inSeconds, double outSeconds,
                                  const QString &name);
    Q_INVOKABLE void addFromFile(const QString &path, const QString &name);
    Q_INVOKABLE void rename(const QString &id, const QString &name);
    Q_INVOKABLE void remove(const QString &id);
    // Where the reference recording can be played from; empty when the voice has none.
    Q_INVOKABLE QUrl referenceUrl(const QString &id) const;
    // Every voice as {id, name, builtIn, gender, style, photo, ready}, for the gallery's filters.
    Q_INVOKABLE QVariantList allVoices() const;
    // Looks for the voices of the extra again (after it was installed or removed).
    Q_INVOKABLE void reloadReadyVoices();
    Q_INVOKABLE QString nameFor(const QString &id) const;
    Q_INVOKABLE int indexOfId(const QString &id) const;

    Q_INVOKABLE void startRecording();
    Q_INVOKABLE void stopRecordingAndAdd(const QString &name);
    Q_INVOKABLE void cancelRecording();
    Q_INVOKABLE void cancelEncoding();
    // The person who speaks `lang` as described. who: woman, man, girl, boy; age: young, adult, elderly; both may be
    // empty. sample: what the proposals say (the language's own sentence when empty). country: whose accent, one of
    // designCountries (the first when empty). Asking again brings other people.
    Q_INVOKABLE void design(const QString &description, const QString &lang, const QString &who = {},
                            const QString &age = {}, const QString &sample = {}, const QString &country = {});
    // The accents a language can be asked for in: [{code, label}]; empty when there is only one.
    Q_INVOKABLE QVariantList designCountries(const QString &lang) const;
    Q_INVOKABLE QString designSample(const QString &lang) const;
    static constexpr int kMinSample = 40, kMaxSample = 250;
    // As the model is asked, the person's own words inside. Chosen by ear among four ways of asking (0.43): a woman
    // or a man in English, by the country and city they are from, or they sound like a foreigner who learnt the
    // language; a Spanish-speaking child in Spanish and as a real one, or it sounds like a cartoon; an elderly
    // person in the short form, the one that sounded best.
    static QString designPrompt(const QString &description, const QString &lang, const QString &who, const QString &age,
                                const QString &country = {});
    Q_INVOKABLE void cancelDesign();
    // Keeps a proposal (from 0) as a voice with that name; the others are thrown away.
    Q_INVOKABLE bool keepProposal(int index, const QString &name);
    Q_INVOKABLE void discardProposals();
    bool designing() const { return !m_designJobId.isEmpty(); }
    double designProgress() const { return m_designProgress; }
    QString designStatus() const { return m_designStatus; }
    QVariantList proposals() const;
    // Jobs in JobRegistry (get_job), empty when idle.
    QString designJobId() const { return m_designJobId; }
    QString encodeJobId() const { return m_encodeJobId; }
    double encodeProgress() const { return m_encodeProgress; }
    QString encodeStatus() const { return m_encodeStatus; }

    // Whether that voice was made up from a description and the model that did it is here to speak in `lang`.
    bool speaksAsMadeUp(const QString &id, const QString &lang) const;
    // Blocking: loads the model if needed and re-encodes a stale cache. Worker threads only.
    std::optional<SpeechVoice> conditioning(const QString &id, const QString &lang, QString *err);

    static bool writeFlac24k(const QString &path, const std::vector<float> &pcm, QString *err);

signals:
    void recordingChanged();
    void recordingSecondsChanged();
    void levelChanged();
    void encodingChanged();
    void encodeProgressChanged();
    void designChanged();
    void voiceAdded(const QString &id);
    void error(const QString &message);

private:
    struct Entry
    {
        QString id;
        QString name;
        QString source;
        QDateTime created;
        bool builtIn = false;
        QString gender;
        QString style;
        QString reference; // a ready voice's recording, in the extra
        QString sample;    // what its ▷ plays
        QString photo;     // portrait.jpg in the extra, when there is one
    };
    QList<Entry> readyVoices() const;

    void addVoice(const QString &path, double inSeconds, double outSeconds, const QString &name,
                  const QString &source, bool removeSource);
    void setEncoding(bool encoding);

    AppController *m_app = nullptr;
    TtsController *m_tts = nullptr;
    drift::AudioRecorder m_recorder;
    QList<Entry> m_entries;
    bool m_encoding = false;
    QString m_encodeJobId;
    double m_encodeProgress = 0.0;
    QString m_encodeStatus;
    QString m_recordingPath;
    struct Proposal
    {
        QString path;
        double seconds = 0.0;
        drift::QwenVoice voice;
    };
    QList<Proposal> m_proposals;
    QTimer m_jobWatch;
    QString m_designJobId;
    double m_designProgress = 0.0;
    QString m_designStatus;
    QString m_designAsked; // description and language asked last, and how many times
    int m_designRound = 0;
};
