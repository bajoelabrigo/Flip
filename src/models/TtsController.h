#pragma once

#include "core/SubtitleCue.h"
#include "VoiceLibrary.h"
#include "engine/ChatterboxTts.h"
#include "engine/QwenTts.h"
#include "engine/SpeechText.h"

#include <QJsonObject>
#include <QObject>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QUrl>
#include <QVariantList>

#include <atomic>
#include <functional>
#include <memory>
#include <vector>

class AppController;
class JobContext;
class VoiceLibrary;

// Local Chatterbox text-to-speech, reached from QML as EditorState.tts. Owns the one shared engine:
// loading it takes about a minute, so it is loaded once on first use (warmUp() starts that early)
// and kept. Every job that touches it runs on JobRegistry's single model lane, which is what keeps
// two of them from using the engine at once.
class TtsController : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool available READ available NOTIFY availableChanged)
    Q_PROPERTY(bool modelLoaded READ modelLoaded NOTIFY loadStateChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadStateChanged)
    Q_PROPERTY(bool running READ running NOTIFY runningChanged)
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString lastVoice READ lastVoice NOTIFY lastUsedChanged)
    Q_PROPERTY(QString lastLanguage READ lastLanguage NOTIFY lastUsedChanged)
    Q_PROPERTY(double lastExaggeration READ lastExaggeration NOTIFY lastUsedChanged)
    // What the Voz tab shows, kept here: the tab is unloaded when another one is opened (0.30).
    Q_PROPERTY(QString draftScript MEMBER m_draftScript NOTIFY panelStateChanged)
    Q_PROPERTY(QString lastResultText MEMBER m_lastResultText NOTIFY panelStateChanged)
    Q_PROPERTY(bool lastResultOk MEMBER m_lastResultOk NOTIFY panelStateChanged)
    // The take (0.30, as CapCut and ElevenLabs): the script spoken sentence by sentence, heard
    // before it goes on the timeline. [{text, url, seconds}] per sentence.
    Q_PROPERTY(QVariantList sentences READ sentences NOTIFY takeChanged)
    Q_PROPERTY(bool hasTake READ hasTake NOTIFY takeChanged)
    Q_PROPERTY(QUrl takeUrl READ takeUrl NOTIFY takeChanged)
    Q_PROPERTY(double takeSeconds READ takeSeconds NOTIFY takeChanged)
    // Each sentence listened to with the app's own transcriber and said again when what is heard is not
    // what was written (0.42). canCheck: a speech recognition model is installed.
    Q_PROPERTY(bool checkSpeech READ checkSpeech WRITE setCheckSpeech NOTIFY checkChanged)
    Q_PROPERTY(bool canCheck READ canCheck NOTIFY checkChanged)
    // The two voice models an extra each can bring (0.42). engine: "expressive" or "natural"; the choice
    // only shows when both are installed.
    Q_PROPERTY(QString engine READ engineId WRITE setEngineId NOTIFY engineChanged)
    Q_PROPERTY(bool hasNatural READ hasNatural NOTIFY engineChanged)
    Q_PROPERTY(bool hasExpressive READ hasExpressive NOTIFY engineChanged)
    // The model that makes up a voice from a description (VoiceLibrary::design) is installed (0.43).
    Q_PROPERTY(bool hasDesign READ hasDesign NOTIFY engineChanged)
    // Editing the script of a voice already on the timeline: inserting replaces that clip's audio.
    Q_PROPERTY(bool replacing READ replacing NOTIFY takeChanged)
    Q_PROPERTY(double lastSpeed READ lastSpeed NOTIFY lastUsedChanged)
    Q_PROPERTY(double lastPitch READ lastPitch NOTIFY lastUsedChanged)

public:
    TtsController(AppController *app, QObject *parent = nullptr);
    ~TtsController() override;

    void setVoices(VoiceLibrary *voices) { m_voices = voices; }

    bool available() const { return m_available; }
    bool modelLoaded() const { return m_loaded.load(); }
    bool loading() const { return m_loading.load(); }
    bool running() const { return m_running; }
    double progress() const { return m_progress; }
    QString status() const { return m_status; }
    QString lastVoice() const;
    QString lastLanguage() const;
    double lastExaggeration() const;

    // [{code, label}] for the languages the model supports.
    Q_INVOKABLE QVariantList languageOptions() const;
    Q_INVOKABLE void warmUp();
    Q_INVOKABLE void cancel();
    // Speaks the script into a take: one sentence at a time ([pausa 1s] marks a silence, a blank
    // line a longer breath), with speed and pitch applied after (they keep the voice's character).
    // A dialogue (lines «Ana: …», «Luis: …») speaks each person with their voice from
    // speakerVoices {name: voiceId}; the rest with voiceId.
    Q_INVOKABLE void generate(const QString &text, const QString &voiceId, const QString &lang,
                              double exaggeration, double speed = 1.0, double pitch = 1.0,
                              const QVariantMap &speakerVoices = {});
    // The people of a dialogue script, in the order they first speak (empty for a plain script).
    Q_INVOKABLE QStringList scriptSpeakers(const QString &text) const;
    // The script as [{speaker, text}] parts: a line «Name: words» starts that person's part.
    static QList<QPair<QString, QString>> dialogueParts(const QString &text);
    // Speaks one sentence of the take again (with these settings) and rebuilds the take.
    Q_INVOKABLE void regenerateSentence(int index, const QString &voiceId, const QString &lang, double exaggeration);
    // New speed and pitch for the take, without speaking it again.
    Q_INVOKABLE void retune(double speed, double pitch);
    // The take on the timeline at the playhead (or in place of the clip being edited), with its
    // captions when asked; then the take is cleared.
    // Returns the clip it became, empty when nothing was placed.
    Q_INVOKABLE QString insertTake(bool captions);
    // Where the next take goes, seconds, even past the end of the timeline; -1 = the playhead.
    void setInsertAt(double seconds) { m_insertAtSeconds = seconds; }
    Q_INVOKABLE void discardTake();
    // A voice the app spoke keeps its script (MediaAsset::generator): read it, or open it in the
    // Voz tab to change and speak again (editRequested), replacing that clip's audio.
    Q_INVOKABLE QString clipScript(int trackIndex, int clipIndex) const;
    Q_INVOKABLE void editClipScript(int trackIndex, int clipIndex);
    // A text clip's words as the script; the voice is then added where the text starts.
    Q_INVOKABLE void speakTextClip(int trackIndex, int clipIndex);
    // A script from a .txt, .md or .docx file; empty when it cannot be read.
    Q_INVOKABLE QString readScriptFile(const QUrl &url) const;
    // The spoken file of that clip, saved where the user says (FLAC, as it was made).
    Q_INVOKABLE bool saveClipVoice(int trackIndex, int clipIndex, const QUrl &url) const;
    // The music on the other audio tracks goes down while this voice speaks (After Effects' and
    // CapCut's ducking); how many music clips were lowered.
    Q_INVOKABLE int duckMusicUnder(int trackIndex, int clipIndex);

    QString engineId() const { return m_natural.load() ? QStringLiteral("natural") : QStringLiteral("expressive"); }
    void setEngineId(const QString &id);
    bool hasNatural() const { return m_hasNatural; }
    bool hasExpressive() const { return m_hasExpressive; }
    bool hasDesign() const { return m_hasDesign; }

    bool checkSpeech() const;
    void setCheckSpeech(bool on);
    bool canCheck() const { return m_canCheck; }
    // How names and words are said, taught by the person: [{lang, write, say}] in that language.
    Q_INVOKABLE QVariantList pronunciations(const QString &lang) const;
    // An empty `say` forgets the word. False when there is nothing to keep.
    Q_INVOKABLE bool setPronunciation(const QString &lang, const QString &write, const QString &say);
    // The text as the voice will say it: numbers in words and the taught words in place.
    Q_INVOKABLE QString spokenPreview(const QString &text, const QString &lang) const;
    static QList<drift::Pronunciation> pronunciationList(const QString &lang);

    // The script in sentences, each with the silence after it (seconds).
    static QList<QPair<QString, double>> splitScript(const QString &text);
    // The silence the script starts with, in seconds: [pausa 1s] before the first word.
    static double leadingPause(const QString &text);
    // Speed (tempo, the pitch kept) and pitch on 24 kHz mono speech.
    static std::vector<float> retuned(const std::vector<float> &pcm, double speed, double pitch);

    QVariantList sentences() const;
    bool hasTake() const { return !m_takePath.isEmpty(); }
    QUrl takeUrl() const { return m_takePath.isEmpty() ? QUrl() : QUrl::fromLocalFile(m_takePath); }
    double takeSeconds() const { return m_takeSeconds; }
    bool replacing() const { return !m_replaceClipId.isEmpty(); }
    double lastSpeed() const;
    // The running take's job in JobRegistry (get_job), empty when idle.
    QString jobId() const { return m_jobId; }
    double lastPitch() const;
    // The subtitle clip at (trackIndex, clipIndex): one voiced clip per caption, on new audio tracks.
    Q_INVOKABLE void voiceoverFromSubtitles(int trackIndex, int clipIndex, const QString &voiceId,
                                            const QString &lang, double exaggeration);

    // Model-lane workers only: loads on first use, then reuses the session.
    bool ensureLoaded(QString *err);
    // The same for the voice that is to speak: one made up from a description is spoken by the model that made it.
    bool ensureLoadedFor(const QString &voiceId, const QString &lang, QString *err);
    // Gives the engines' memory back; the next use loads them again.
    void unloadEngines();
    // Which model speaks: Qwen3-TTS («natural») or Chatterbox («expressive»). Fixed while a take is made.
    bool naturalSpeaks() const { return m_natural.load(); }
    drift::QwenTts &naturalEngine() { return m_qwen; }
    drift::ChatterboxTts &engine() { return m_engine; }

public slots:
    void refreshAvailability();

signals:
    void availableChanged();
    void loadStateChanged();
    void runningChanged();
    void progressChanged();
    void statusChanged();
    void lastUsedChanged();
    void panelStateChanged();
    void takeChanged();
    void checkChanged();
    void engineChanged();
    void pronunciationsChanged();
    // editClipScript: {text, voice, lang, exaggeration, speed, pitch} for the Voz tab to show.
    void editRequested(const QVariantMap &settings);
    void finished(bool ok, const QString &message);

private:
    struct Line
    {
        QString text;
        double pauseAfter = 0.0;
        QString voiceId; // the speaker's voice in a dialogue; empty = the take's
        std::shared_ptr<const std::vector<float>> pcm;
        QString path;
        double seconds = 0.0;
        int redo = 0; // times this sentence was said again (each is another reading)
        double pauseBefore = 0.0; // only of the first one: a script that starts with [pausa 1s]
        QString heard;            // what the transcriber heard, when the sentence was checked
        bool doubtful = false;    // it does not match what is written, not even after saying it again
    };
    // How a sentence is spoken: read on the GUI thread, used by the job.
    struct SpeakOptions
    {
        QString lang;
        float exaggeration = 0.5f;
        bool check = false;
        QList<drift::Pronunciation> pronunciations;
    };
    struct Reading
    {
        std::vector<float> pcm; // empty: cancelled or failed
        QString heard;
        bool doubtful = false;
    };
    enum class Stage { Speaking, Listening, Again };
    SpeakOptions speakOptions(const QString &lang, double exaggeration) const;
    // One sentence, numbers and names in words; with check, listened to and said again up to three
    // times, keeping the best. Model-lane workers only.
    Reading speakSentence(const QString &text, const SpeechVoice &voice, const SpeakOptions &options,
                          unsigned variant, const std::function<bool(double, Stage)> &progress, QString *err);
    static double gapAfter(const Line &line, double speed);
    static QList<drift::SubtitleCue> takeCues(const QList<Line> &lines, double speed, int lineWidth);
    struct TakeFiles
    {
        QString path;
        double seconds = 0.0;
        int redo = 0; // times this sentence was said again (each is another reading)
        QStringList linePaths;
        QList<double> lineSeconds;
        QString error;
    };
    // Writes each sentence and the whole take, retuned. Any thread.
    static TakeFiles writeTake(const QList<Line> &lines, double speed, double pitch, const QString &script);
    void adoptTake(const QList<Line> &lines, const TakeFiles &files);
    QString takeReadyMessage() const;
    void chooseEngine();
    QStringList speechLanguages() const;
    void clearTakeFiles(bool keepTake);
    void startTakeJob(const QString &label, std::function<void(JobContext &)> work,
                      std::function<void()> done);

    QList<Line> m_lines;
    QString m_takePath;
    double m_takeSeconds = 0.0;
    QJsonObject m_lastTakeResult;
    QString m_takeScript;
    QString m_lastTriedScript; // the script generated last, and how many times in a row
    int m_scriptTries = 0;
    QString m_takeVoice;
    QString m_takeLang;
    double m_takeExaggeration = 0.5;
    double m_takeSpeed = 1.0;
    double m_takePitch = 1.0;
    QString m_replaceClipId;
    double m_insertAtSeconds = -1.0; // where the take goes (a text read aloud); -1 = the playhead
    QString m_draftScript;
    QString m_lastResultText;
    bool m_lastResultOk = true;
    void remember(const QString &voiceId, const QString &lang, double exaggeration);
    void pollJob();
    void endJob();
    // The voice model holds several GB: given back after a while without use.
    void releaseIdleModel();
    void setStatus(const QString &status);

    AppController *m_app = nullptr;
    VoiceLibrary *m_voices = nullptr;
    drift::ChatterboxTts m_engine;
    drift::QwenTts m_qwen;
    drift::QwenTts m_designer{drift::QwenTts::Model::Design};
    std::atomic<bool> m_natural{false};
    enum class Engine { Expressive, Natural, Designer };
    bool ensureEngine(Engine wanted, QString *err);
    Engine m_loadedEngine = Engine::Expressive; // which one m_loaded is about; model lane only
    bool m_hasExpressive = false;
    bool m_hasNatural = false;
    bool m_hasDesign = false;
    bool m_available = false;
    bool m_canCheck = false;
    std::atomic<bool> m_loadedWhisper{false}; // by a check: given back with the voice model
    std::atomic<bool> m_loaded{false};
    std::atomic<bool> m_loading{false};
    bool m_running = false;
    QTimer m_idle;
    double m_progress = 0.0;
    QString m_status;
    QString m_jobId;
    QString m_loadJobId;
    QTimer m_poll;
    bool m_shownLoaded = false;
    bool m_shownLoading = false;
};
