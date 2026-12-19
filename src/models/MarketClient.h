#pragma once

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QStringList>
#include <QUrl>
#include <QVariantList>
#include <QVariantMap>

#include <functional>
#include <memory>

class AssetLibrary;
class AccountController;
class QNetworkAccessManager;
class QNetworkReply;
class QNetworkRequest;
class QTimer;

// Talks to market.cutwire.org. Lives in the app layer, not driftengine, so tools/ and tests/
// that do not need the marketplace keep working with no extra network stack.
//
// Catalog, search, and download jobs are the only store the UI knows. Providers are data from
// GET /catalog, not adapters in this client. Downloaded files land under AppData/marketplace
// and are imported through AssetLibrary as local copies we own.
class MarketClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool configured READ configured CONSTANT)
    Q_PROPERTY(bool consented READ consented NOTIFY consentedChanged)
    Q_PROPERTY(bool catalogLoading READ catalogLoading NOTIFY catalogLoadingChanged)
    Q_PROPERTY(QString catalogError READ catalogError NOTIFY catalogErrorChanged)
    Q_PROPERTY(bool catalogErrorRetryable READ catalogErrorRetryable NOTIFY catalogErrorChanged)
    Q_PROPERTY(QVariantList types READ types NOTIFY catalogChanged)
    Q_PROPERTY(QString activeTypeId READ activeTypeId WRITE setActiveTypeId NOTIFY activeTypeIdChanged)
    Q_PROPERTY(QString activeProviderId READ activeProviderId WRITE setActiveProviderId
                   NOTIFY activeProviderIdChanged)
    Q_PROPERTY(QVariantList providers READ providers NOTIFY providersChanged)
    Q_PROPERTY(QVariantList filters READ filters NOTIFY providersChanged)
    Q_PROPERTY(bool canSearch READ canSearch NOTIFY providersChanged)
    Q_PROPERTY(bool canResolve READ canResolve NOTIFY providersChanged)
    // "All sources": activeProviderId "*" searches every source of the active type that has
    // no download limit, in parallel. Metered sources are only searched on their own, so
    // browsing never spends someone's quota on results they did not ask for.
    Q_PROPERTY(bool canSearchAll READ canSearchAll NOTIFY providersChanged)
    // Where stock downloads are saved. Empty until the user first picks a folder; persisted.
    Q_PROPERTY(QUrl lastDownloadDir READ lastDownloadDir WRITE setLastDownloadDir
                   NOTIFY lastDownloadDirChanged)
    Q_PROPERTY(QVariantMap quota READ quota NOTIFY quotaChanged)
    Q_PROPERTY(QVariantList items READ items NOTIFY itemsChanged)
    Q_PROPERTY(bool searching READ searching NOTIFY searchingChanged)
    Q_PROPERTY(QString searchError READ searchError NOTIFY searchErrorChanged)
    Q_PROPERTY(bool searchErrorRetryable READ searchErrorRetryable NOTIFY searchErrorChanged)
    // The frozen `code` behind searchError, or empty when the failure did not carry one. The
    // message is what to show; this is for deciding what to *offer* alongside it, which differs
    // per code — not_found can be opened in a browser, auth_required gets no call to action at
    // all. `reason` is deliberately not exposed: it is additive and must degrade to the bare
    // code, which isRetryable() already does in here.
    Q_PROPERTY(QString searchErrorCode READ searchErrorCode NOTIFY searchErrorChanged)
    Q_PROPERTY(bool hasMore READ hasMore NOTIFY itemsChanged)
    Q_PROPERTY(int downloadsRevision READ downloadsRevision NOTIFY downloadsRevisionChanged)
    // Every job this session has seen, oldest first, finished ones included. The download
    // manager renders this; the asset cards keep using downloadInfo() for their own item.
    Q_PROPERTY(QVariantList downloads READ downloads NOTIFY downloadsRevisionChanged)
    Q_PROPERTY(int activeDownloadCount READ activeDownloadCount NOTIFY downloadsRevisionChanged)
    Q_PROPERTY(int maxConcurrentDownloads READ maxConcurrentDownloads CONSTANT)
    Q_PROPERTY(bool authenticated READ authenticated NOTIFY authChanged)
    Q_PROPERTY(QString accountName READ accountName NOTIFY authChanged)
    Q_PROPERTY(int coins READ coins NOTIFY authChanged)
    // What this account got from Stock, newest first, kept on the server so it follows the person
    // to another machine: templates as full items (they can be installed again), photos and videos
    // as {id, type, title, thumb_url}. Each has obtained_at, last_at and times.
    Q_PROPERTY(QVariantList library READ library NOTIFY libraryChanged)
    // Stock's home: what the "All" type shows while nothing is searched. Shelves
    // {id, kind (season | trending | new | collection | popular), title, items[]}, items of any
    // type, each with its own `type` and `delivery`.
    Q_PROPERTY(QVariantList home READ home NOTIFY homeChanged)
    Q_PROPERTY(bool homeLoading READ homeLoading NOTIFY homeChanged)
    // What Stock added since the person last opened it: a count for the badge on the Stock tab
    // and a line for its tooltip ("12 templates · 3 sounds").
    Q_PROPERTY(int newsCount READ newsCount NOTIFY newsChanged)
    Q_PROPERTY(QString newsSummary READ newsSummary NOTIFY newsChanged)
    Q_PROPERTY(QVariantList news READ news NOTIFY newsChanged)
    // «Ask for a template»: {id, text, type, type_label, votes, voted, mine, status, created_at}.
    Q_PROPERTY(QVariantList requests READ requests NOTIFY requestsChanged)
    Q_PROPERTY(bool requestsLoading READ requestsLoading NOTIFY requestsChanged)
    // Stock templates for "Use with my photos" and "Change template", apart from the Stock tab's
    // own search so neither disturbs the other (fetchTemplateSuggestions).
    Q_PROPERTY(QVariantList templateSuggestions READ templateSuggestions NOTIFY templateSuggestionsChanged)
    Q_PROPERTY(bool templateSuggestionsLoading READ templateSuggestionsLoading NOTIFY templateSuggestionsChanged)
    // Titles › Trending: every text style in Stock (the trending ones first), page by page.
    Q_PROPERTY(QVariantList textTrends READ textTrends NOTIFY textTrendsChanged)
    Q_PROPERTY(bool textTrendsLoading READ textTrendsLoading NOTIFY textTrendsChanged)
    Q_PROPERTY(bool textTrendsHasMore READ textTrendsHasMore NOTIFY textTrendsChanged)
    // Effects › Trending: Stock's effects (type "effect"), page by page.
    Q_PROPERTY(QVariantList effectTrends READ effectTrends NOTIFY effectTrendsChanged)
    Q_PROPERTY(bool effectTrendsLoading READ effectTrendsLoading NOTIFY effectTrendsChanged)
    Q_PROPERTY(bool effectTrendsHasMore READ effectTrendsHasMore NOTIFY effectTrendsChanged)
    // What Stock counts as trending this week: the ids on the home's «Tendencias de la semana»
    // shelf (the most downloaded). Empty signed out, filled with the first panel's Tendencias.
    Q_PROPERTY(QStringList weeklyTrendingIds READ weeklyTrendingIds NOTIFY weeklyTrendingChanged)
    // Bumped when a starred Stock item's card is kept or forgotten (stockFavoriteItems).
    Q_PROPERTY(int favoriteItemsRevision READ favoriteItemsRevision NOTIFY favoriteItemsChanged)

public:
    // Installs a Stock download whose delivery is not "media" or "scene-template" (a LUT, a look,
    // a text style or animation, a transition, a shape). The editor provides it; `done` must run
    // exactly once: ok, a short phrase saying where it went, the installed path, an error, and the
    // id it has in its panel (placedId), when it has one.
    using InstallDone = std::function<void(bool ok, const QString &where, const QString &installedPath,
                                           const QString &error, const QString &localId)>;
    using StockInstaller = std::function<void(const QString &delivery, const QString &path,
                                              const QString &title, const InstallDone &done)>;
    void setStockInstaller(StockInstaller installer) { m_installer = std::move(installer); }
    // The deliveries the installer handles.
    static bool isInstalledDelivery(const QString &delivery);
    explicit MarketClient(QObject *parent = nullptr);
    ~MarketClient() override;

    void setAssetLibrary(AssetLibrary *library);
    // Flip Studio: requests carry the Flip Studio account's token instead of the marketplace's
    // own sign-in, and no machine-derived client id is sent.
    void setAccount(AccountController *account);
    AccountController *account() const; // defined where AccountController is complete

    bool configured() const;
    bool consented() const { return m_consented; }
    bool catalogLoading() const { return m_catalogLoading; }
    QString catalogError() const { return m_catalogError; }
    bool catalogErrorRetryable() const { return m_catalogErrorRetryable; }
    QVariantList types() const { return m_types; }
    QString activeTypeId() const { return m_activeTypeId; }
    void setActiveTypeId(const QString &id);
    QString activeProviderId() const { return m_activeProviderId; }
    void setActiveProviderId(const QString &id);
    QVariantList providers() const;
    QVariantList filters() const;
    bool canSearch() const;
    bool canResolve() const;
    bool canSearchAll() const { return allProviderIds().size() >= 2; }
    QUrl lastDownloadDir() const { return m_lastDownloadDir; }
    void setLastDownloadDir(const QUrl &dir);
    QVariantMap quota() const { return m_quota; }
    QVariantList items() const { return m_items; }
    // The last search's words and filter values (what search() was given), for putting it back.
    QString query() const { return m_query; }
    // The number of the latest search started, and of the latest whose answer (items or error) has arrived.
    int searchGeneration() const { return m_searchGeneration; }
    int searchDoneGeneration() const { return m_searchDoneGeneration; }
    // The "all providers" fan-out (MCP waits on it differently).
    bool searchingAll() const { return m_activeProviderId == QLatin1String("*"); }
    QVariantMap filterValues() const { return m_filterValues; }
    // Results found apart from the panel's grid (an agent's search over MCP), still known to itemById() so
    // they can be downloaded after the panel's own search has been put back.
    void rememberItems(const QVariantList &items);
    bool searching() const { return m_searching; }
    QString searchError() const { return m_searchError; }
    bool searchErrorRetryable() const { return m_searchErrorRetryable; }
    QString searchErrorCode() const { return m_searchErrorCode; }
    bool hasMore() const;
    int downloadsRevision() const { return m_downloadsRevision; }
    QVariantList downloads() const;
    int activeDownloadCount() const;
    int maxConcurrentDownloads() const;
    bool authenticated() const;
    QString accountName() const;
    int coins() const { return m_coins; }

    // The one-time opt-in gate. Nothing in the store — catalog, search, resolve or download —
    // is offered until this has been given, so a user cannot reach a rate-limited third-party
    // download without having read what it is.
    Q_INVOKABLE void acceptTerms();

    Q_INVOKABLE void refreshCatalog();
    Q_INVOKABLE void search(const QString &query, const QVariantMap &filterValues = {});
    Q_INVOKABLE void resolveUrl(const QString &url);
    Q_INVOKABLE void loadMore();
    // destinationDir is where the finished file is written before it is imported into the
    // bin. Empty falls back to the app data area, which is what happens for anything that
    // starts a download without going through the folder prompt.
    Q_INVOKABLE void download(const QString &itemId, const QString &variantId = QString(),
                              const QUrl &destinationDir = QUrl(),
                              const QString &title = QString(),
                              const QString &mediaKind = QString());
    // Stock › Templates: puts the template on the timeline, downloading and installing it first
    // when this machine does not have it yet (sceneTemplateReady carries it to the editor).
    Q_INVOKABLE void useSceneTemplate(const QString &itemId, const QString &title = QString());
    Q_INVOKABLE void refreshLibrary();
    // Takes an item off the account's list (the files on this machine stay).
    Q_INVOKABLE void removeFromLibrary(const QString &itemId);
    QVariantList library() const { return m_accountLibrary; }

    QVariantList home() const { return m_home; }
    bool homeLoading() const { return m_homeLoading; }
    Q_INVOKABLE void refreshHome();
    int newsCount() const { return m_newsCount; }
    QString newsSummary() const { return m_newsSummary; }
    QVariantList news() const { return m_news; }
    // Asks the service what is new since the Stock tab was last opened.
    Q_INVOKABLE void checkNews();
    // The Stock tab was opened: the badge goes and the next check counts from now.
    Q_INVOKABLE void markNewsSeen();
    QVariantList requests() const { return m_requests; }
    bool requestsLoading() const { return m_requestsLoading; }
    Q_INVOKABLE void refreshRequests(const QString &sort = QStringLiteral("top"));
    // Answers on requestSubmitted.
    Q_INVOKABLE void submitRequest(const QString &text, const QString &type);
    Q_INVOKABLE void voteRequest(const QString &requestId);
    // "1,2 k" for 1234 in Spanish, "1.2K"-style in English: the uses count on a card.
    Q_INVOKABLE QString compactCount(qint64 n) const;
    // How an item is delivered: its own `delivery`, its type's, or "media".
    Q_INVOKABLE QString deliveryForItem(const QVariantMap &item) const;

    // Favorites kept with the account (GET/PUT /v1/me/favorites). Fetching answers on
    // favoritesFetched; a push is debounced and answers on favoritesPushed.
    void fetchFavorites();
    void pushFavorites(const QVariantMap &favorites);
    // Asks Stock for templates taking about this many photos (the server's "photos" buckets, the
    // given one and the next) in this shape ("vertical" | "horizontal" | "square", or empty).
    // Needs a signed-in account; results land in templateSuggestions.
    Q_INVOKABLE void fetchTemplateSuggestions(const QString &photoBucket, const QString &nextBucket,
                                              const QString &shape);
    QVariantList templateSuggestions() const { return m_templateSuggestions; }
    // Needs a signed-in account. `more` appends the next page; without it the list starts over.
    Q_INVOKABLE void fetchTextTrends(bool more = false);
    QVariantList textTrends() const { return m_textTrends; }
    bool textTrendsLoading() const { return m_textTrendsLoading; }
    bool textTrendsHasMore() const { return !m_textTrendsCursor.isEmpty(); }
    Q_INVOKABLE void fetchEffectTrends(bool more = false);
    QVariantList effectTrends() const { return m_effectTrends; }
    bool effectTrendsLoading() const { return m_effectTrendsLoading; }
    bool effectTrendsHasMore() const { return !m_effectTrendsCursor.isEmpty(); }
    bool templateSuggestionsLoading() const { return m_templateSuggestionsPending > 0; }

    // ---- Stock in each panel (0.22, as the web's stockTrends.ts / stockPanels.ts) ----------------
    // Every Stock type also shows in its own panel: a «Tendencias» chip first with all of it, page
    // by page (the trending first, in the server's order), and the rest of it spread over the
    // panel's chips by category too. A list is named by a key
    // ("top:<type>" or "chip:<type>:<category>,<category>") and read with panelList(key).
    // Needs a signed-in account; every list starts over after signing in or out.
    // Fetches a type's Tendencias (empty `categories`) or the Stock items of those categories, one
    // category after the other, page by page (`more` appends the next page).
    Q_INVOKABLE QString fetchPanelList(const QString &type, const QStringList &categories = {}, bool more = false);
    Q_INVOKABLE QString panelListKey(const QString &type, const QStringList &categories = {}) const;
    // {items, loading, loaded, hasMore, error} of a list; an empty map before it is asked for.
    Q_INVOKABLE QVariantMap panelList(const QString &key) const;
    // Stock's categories of a type as the server names them [{id, label}]; asks for the catalogue
    // once when it is not in yet (catalogChanged answers). Empty signed out.
    Q_INVOKABLE QVariantList stockCategories(const QString &type);
    // Where Stock's categories of `type` go among a panel's chips (`localChips`: ids, or
    // {id, label}): {extra: [{id: "stock:<category>", label}], categoriesOf: {<chip id>: [<category>, …]}}.
    // A category whose name is a chip's name joins that chip, and «Tendencias» makes no chip of its own.
    Q_INVOKABLE QVariantMap stockChips(const QString &type, const QVariantList &localChips);
    // Whether a Stock card wears the flame: the server says so, it is on this week's shelf, its
    // category is a trend, or it is our own and of a type with a panel (each panel's Tendencias
    // lists all of its type); Pexels' and Pixabay's are not.
    Q_INVOKABLE bool isTrendingItem(const QVariantMap &item) const;
    QStringList weeklyTrendingIds() const { return QStringList(m_weeklyTrending.cbegin(), m_weeklyTrending.cend()); }
    // What a Stock item became here when it was last installed or imported: an effect's,
    // transition's, shape's, LUT's ("user:<file>"), style's or preset's id, or a Media asset id.
    Q_INVOKABLE QString placedId(const QString &itemId) const;
    // The favorites group of a Stock item, as the panel it shows in names it (the web's
    // stockFavorites.ts › STOCK_FAV_GROUP), and its key there: "stock:<type>:<id>".
    Q_INVOKABLE QString stockFavoriteGroup(const QVariantMap &item) const;
    Q_INVOKABLE QString stockFavoriteKey(const QString &itemId) const;
    // Keeps what a starred card looks like, so the panel's Favoritos shows it before it is
    // downloaded (and on another computer it is drawn from its key alone).
    Q_INVOKABLE void keepFavoriteItem(const QVariantMap &item);
    // The Stock items among these starred keys (EditorState.assetFavoriteIds), of these types
    // (all of them when empty).
    Q_INVOKABLE QVariantList stockFavoriteItems(const QStringList &keys, const QStringList &types = {},
                                                const QString &group = QString()) const;
    int favoriteItemsRevision() const { return m_favoriteItemsRevision; }
    // The scene template id a Stock item stands for ("flip:template:<id>"), or empty.
    Q_INVOKABLE QString sceneTemplateIdForItem(const QString &itemId) const;
    Q_INVOKABLE bool sceneTemplateInstalled(const QString &itemId) const;
    // Templates deleted from this computer (AppController::deleteSceneTemplates): their finished downloads and
    // history rows go, so their Stock cards offer the download again.
    void forgetSceneTemplates(const QStringList &templateIds);
    // Whether this template is on the account's list or the open Stock page (My templates), installed here or not.
    bool knowsTemplate(const QString &templateId) const;
    // Forgets finished, failed and cancelled jobs. Running ones are left alone.
    Q_INVOKABLE void clearFinishedDownloads();
    Q_INVOKABLE void retryDownload(const QString &itemId);
    Q_INVOKABLE void cancelDownload(const QString &itemId);
    // Drops an in-flight search or resolve. Distinct from cancelDownload: this is the
    // request that fills the grid, not one of the per-item jobs.
    Q_INVOKABLE void cancelSearch();

    // Moving previews of our own Stock (0.32.6, Jorge: they took seconds to start). A card on screen brings its small
    // file ahead of the pointer, over connections that stay open, and it is kept on disk. previewFile says what a
    // player opens now: the file here, the address for what is not ours (or failed), or nothing while it is coming.
    Q_INVOKABLE QString previewFile(const QString &url) const;
    Q_INVOKABLE void fetchPreview(const QString &url, bool first = false);
    // {status, progress, phase, errorCode, errorMessage, delivery, filePath, assetId, installedId}.
    Q_INVOKABLE QVariantMap downloadInfo(const QString &itemId) const;
    Q_INVOKABLE QVariantMap itemById(const QString &itemId) const;

    // Website redirect (cutwire:// or https://market.cutwire.org/app/auth/callback). True when
    // the URL was consumed so callers must not treat it as a project file.
    Q_INVOKABLE bool handleIncomingUrl(const QUrl &url);
    Q_INVOKABLE void disconnectAccount();
    // Stock items imported on this computer, newest first (title, kind, provider, thumbnail,
    // file, date), kept across runs for Settings › My account.
    Q_INVOKABLE QVariantList downloadHistory() const;
    Q_INVOKABLE void clearDownloadHistory();

    // A signed GET on the Drift API, for other stores that share this identity (Drift Assets).
    QNetworkReply *signedGet(const QString &path) { return get(apiUrl(path)); }

signals:
    void previewReady(const QString &url);
    void consentedChanged();
    void catalogLoadingChanged();
    void catalogErrorChanged();
    void catalogChanged();
    void activeTypeIdChanged();
    void lastDownloadDirChanged();
    void activeProviderIdChanged();
    void providersChanged();
    void quotaChanged();
    void itemsChanged();
    void searchingChanged();
    void searchErrorChanged();
    void downloadsRevisionChanged();
    void downloadProgress(const QString &itemId, double fraction, const QString &phase);
    void downloadFailed(const QString &itemId, const QString &code, const QString &message);
    void downloadImported(const QString &itemId, const QString &name);
    // A template from Stock is installed (or was already): the editor reloads the Templates tab
    // and, when `use` is set, puts it at the playhead.
    void sceneTemplateReady(const QString &templateId, bool use);
    void libraryChanged();
    void homeChanged();
    void newsChanged();
    void requestsChanged();
    void requestSubmitted(bool ok, const QString &message);
    void favoritesFetched(const QVariantMap &favorites, const QDateTime &updatedAt);
    void favoritesPushed(const QDateTime &updatedAt);
    void templateSuggestionsChanged();
    void textTrendsChanged();
    void effectTrendsChanged();
    void panelListChanged(const QString &key);
    void weeklyTrendingChanged();
    void favoriteItemsChanged();
    // A download that installs where the editor keeps it (a LUT, a look, a text style…) is done;
    // `where` says where to find it ("In Titles › Trending").
    void downloadInstalled(const QString &itemId, const QString &name, const QString &where);
    void downloadHistoryChanged();
    // Raised once per job when it is first accepted, so the manager window can show itself
    // without polling activeDownloadCount.
    void downloadStarted(const QString &itemId);
    void authChanged();
    void authFinished(bool ok, const QString &message);

private:
    struct Job;

    bool stockTemplateOutdated(const QString &itemId, const QString &templateId) const;
    static QString apiBase();
    QUrl apiUrl(const QString &path) const;
    QNetworkReply *get(const QUrl &url);
    QNetworkReply *post(const QUrl &url, const QByteArray &body);
    void sign(QNetworkRequest *request, const QByteArray &method, const QByteArray &body) const;
    void applyAuthHeader(QNetworkRequest *request) const;

    void setCatalogLoading(bool loading);
    void setCatalogError(const QString &error, bool retryable = true);
    void setSearching(bool searching);
    void setSearchError(const QString &error, bool retryable = true, const QString &code = {});
    void bumpDownloads();
    QVariantList m_accountLibrary;
    QVariantList m_templateSuggestions;
    int m_templateSuggestionsPending = 0;
    int m_templateSuggestionsGeneration = 0;
    QVariantList m_textTrends;
    QString m_textTrendsCursor;
    bool m_textTrendsLoading = false;
    int m_textTrendsGeneration = 0;
    QVariantList m_effectTrends;
    QString m_effectTrendsCursor;
    bool m_effectTrendsLoading = false;
    int m_effectTrendsGeneration = 0;
    // Stock in each panel: one list per key, and what is used (the home's trending shelf and the
    // most used of all) loaded once per session for every type's Tendencias.
    struct PanelList
    {
        QVariantList items;
        QString cursor; // the next page's; "<category index>:<server cursor>" for a chip list
        bool loading = false;
        bool loaded = false;
        QString error;
        int generation = 0;
    };
    QHash<QString, PanelList> m_panelLists;
    int m_panelGeneration = 0;
    bool m_usageLoaded = false;
    bool m_usageLoading = false;
    QVariantList m_usageWeekly;
    QVariantList m_usageUsed;
    QList<std::function<void(bool)>> m_usageWaiting;
    QSet<QString> m_weeklyTrending;
    bool m_catalogAsked = false;
    QString m_panelAccount; // whose the lists are
    QVariantList m_panelTypes; // the catalogue's types, for stockCategories
    int m_favoriteItemsRevision = 0;
    void loadUsage(const std::function<void(bool)> &then);
    void searchPage(const QString &type, const QString &category, const QString &cursor,
                    const std::function<void(bool ok, const QJsonObject &page)> &then);
    void setPanelList(const QString &key, const PanelList &list);
    void resetPanelLists();
    void mirrorTrends(const QString &key);
    void rememberPlaced(const QString &itemId, const QString &localId);
    // Resolve is a job now, not a synchronous reply: extraction can outlive any sane HTTP
    // timeout, so the POST only creates it and this polls until it is ready or failed.
    void pollResolve();
    void finishResolveFailure(const QJsonObject &problem);
    // Starts as many waiting jobs as the concurrency cap allows. Called whenever a job is
    // added or leaves the running set.
    void pumpDownloadQueue();
    void beginJob(const std::shared_ptr<Job> &job);
    static bool jobIsRunning(const Job &job);
    static bool jobIsFinished(const Job &job);
    QVariantMap jobToMap(const Job &job) const;

    QVariantMap activeType() const;
    QVariantMap activeProvider() const;
    bool hasCapability(const QString &name) const;
    QStringList allProviderIds() const;
    void startFanoutSearch(bool append);
    void applyCatalog(const QJsonArray &types);
    void applySearchPage(const QJsonObject &page, bool append);
    void applyResolvedItem(const QJsonObject &item);
    void startSearch(bool append);
    bool retryAfterAuth(const QString &code, const std::function<void()> &retry);
    void rememberDownload(const QString &itemId, const QString &path, const QString &displayName);
    void abortInFlightSearch();
    void pollJobs();
    void finishJobFile(Job *job, const QJsonObject &file, const QString &attribution);
    void failJob(const QString &itemId, const QString &code, const QString &message);
    void importReadyFile(const QString &itemId, const QString &path, const QString &displayName);
    void finishInstalledJob(const QString &itemId, const QString &path, const QString &displayName,
                            bool ok, const QString &where, const QString &installedPath, const QString &error,
                            const QString &localId);
    // /v1/me/... next to the market base (…/v1/market).
    QUrl accountUrl(const QString &path) const;
    QNetworkReply *sendJson(const QByteArray &verb, const QUrl &url, const QByteArray &body);

    void loadStoredAuth();
    void storeAuth();
    void clearAuth();
    void applyAccount(const QJsonObject &account);
    void exchangeCode(const QString &code, const QString &state);
    void refreshAccessToken(const std::function<void(bool)> &then);
    void fetchMe();

    // Wording of last resort. The service curates the sentence per reason and sanitizes it
    // before it goes out, so these only cover a reply that carried no detail at all — a
    // proxy error page, or a connection that never reached the service.
    static QString fallbackMessageForCode(const QString &code);
    // Whether offering the user a retry is honest. A geoblocked item or an unsupported link
    // will fail identically forever; a timeout or a blocked source may not.
    static bool isRetryable(const QString &code, const QString &reason);
    // Returns the sentence to show. Pass a QNetworkReply error to distinguish a service
    // reply from never having reached the service.
    static QString parseProblem(const QByteArray &body, int httpStatus, QString *codeOut,
                                QString *reasonOut = nullptr, bool *retryableOut = nullptr,
                                int networkError = 0);

    StockInstaller m_installer;
    QVariantList m_home;
    bool m_homeLoading = false;
    // Items seen on the home shelves, so downloads started there find their item.
    QHash<QString, QVariantMap> m_homeItems;
    int m_newsCount = 0;
    QString m_newsSummary;
    QVariantList m_news;
    QString m_newsCheckedAt;
    QVariantList m_requests;
    bool m_requestsLoading = false;
    QString m_requestsSort = QStringLiteral("top");
    QTimer *m_favoritesTimer = nullptr;
    QVariantMap m_pendingFavorites;
    bool m_favoritesRetried = false;

    AssetLibrary *m_library = nullptr;
    QPointer<AccountController> m_account;
    // One token refresh and retry per failed request, so a session the server no longer accepts
    // ends in an error instead of a loop.
    bool m_authRetrying = false;
    static QString previewCachePath(const QString &url);
    void pumpPreviews();
    QStringList m_previewQueue;
    QSet<QString> m_previewsComing;
    QSet<QString> m_previewsFailed;
    bool m_previewCachePruned = false;

    QNetworkAccessManager *m_network = nullptr;
    QTimer *m_pollTimer = nullptr;

    bool m_consented = false;
    bool m_catalogLoading = false;
    QString m_catalogError;
    bool m_catalogErrorRetryable = true;
    QVariantList m_types;
    QString m_activeTypeId;
    QString m_activeProviderId;
    QVariantMap m_quota;

    QVariantList m_items;
    QHash<QString, int> m_itemIndex;
    bool m_searching = false;
    QString m_searchError;
    bool m_searchErrorRetryable = true;
    QString m_searchErrorCode;
    QString m_query;
    QVariantMap m_filterValues;
    QHash<QString, QVariantMap> m_rememberedItems;
    int m_searchGeneration = 0;
    int m_searchDoneGeneration = 0;
    QString m_nextCursor;
    QPointer<QNetworkReply> m_searchReply;
    // "All sources" state: one reply and one cursor per source, and a generation so a
    // superseded fan-out's late replies are dropped rather than merged.
    QList<QPointer<QNetworkReply>> m_fanoutReplies;
    QHash<QString, QString> m_fanoutCursors;
    int m_fanoutGeneration = 0;
    QUrl m_lastDownloadDir;
    QString m_resolveJobId;
    QTimer *m_resolvePollTimer = nullptr;

    QHash<QString, std::shared_ptr<Job>> m_jobs;
    // QHash has no order and the manager lists jobs oldest first, so the order lives here.
    QStringList m_jobOrder;
    int m_downloadsRevision = 0;

    QString m_accessToken;
    QString m_refreshToken;
    qint64 m_tokenExpiresAt = 0;
    QString m_accountId;
    QString m_accountName;
    int m_coins = 0;
    bool m_refreshingToken = false;
};
