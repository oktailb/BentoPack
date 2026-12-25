#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QImage>
#include <QUndoStack>

#include "model/spritedocument.h"
#include "controller/projectcontroller.h"
#include "extractor/extractorregistry.h"
#include "project/sessionmanager.h"
#include "project/projectmanager.h"
#include "zip/miniz.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>

class TestConcurrencyAndSecurity : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    // Concurrency & Async Safety
    void testAsyncBackgroundRemovalSafety();
    void testAsyncOpenSafety();
    void testInterleavedAsyncOperations();

    // Security: Path Traversal & Zip-Slip
    void testUnpackZipRejectsTraversalAndAbsolutePaths();
    void testDeserializeRejectsUnsafeAtlasPaths();
};

void TestConcurrencyAndSecurity::initTestCase()
{
    QString binPlugins = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("plugins"));
    ExtractorRegistry::instance().loadPlugins(binPlugins);
    ExtractorRegistry::instance().loadPlugins(QCoreApplication::applicationDirPath());
}

void TestConcurrencyAndSecurity::cleanupTestCase()
{
}

void TestConcurrencyAndSecurity::testAsyncBackgroundRemovalSafety()
{
    SpriteDocument doc;
    QImage img(100, 100, QImage::Format_ARGB32);
    img.fill(qRgb(0, 255, 0)); // Pure green background
    // Draw some red content
    for (int y = 20; y < 80; ++y) {
        for (int x = 20; x < 80; ++x) {
            img.setPixel(x, y, qRgb(255, 0, 0));
        }
    }
    doc.setAtlas(img);

    QUndoStack stack;
    ProjectController pc(&doc, &stack);

    QSignalSpy spyStarted(&pc, &ProjectController::processingStarted);
    QSignalSpy spyFinished(&pc, &ProjectController::processingFinished);
    QSignalSpy spyBg(&pc, &ProjectController::backgroundRemoved);

    // Launch async background removal
    pc.removeAtlasBackgroundAndRefreshAsync(10, 5, false, 0.5);

    QCOMPARE(spyStarted.count(), 1);

    // Wait for the async worker to finish without hanging or crashing
    QVERIFY(spyFinished.wait(5000));
    QCOMPARE(spyFinished.count(), 1);
    QCOMPARE(spyBg.count(), 1);

    // Verify background removal succeeded
    QVERIFY(!doc.atlas().isNull());
}

void TestConcurrencyAndSecurity::testAsyncOpenSafety()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QString testImgPath = tempDir.filePath(QStringLiteral("test_async.png"));

    QImage img(64, 64, QImage::Format_ARGB32);
    img.fill(Qt::blue);
    QVERIFY(img.save(testImgPath));

    SpriteDocument doc;
    QUndoStack stack;
    ProjectController pc(&doc, &stack);

    QSignalSpy spyStarted(&pc, &ProjectController::processingStarted);
    QSignalSpy spyFinished(&pc, &ProjectController::processingFinished);
    QSignalSpy spyLoaded(&pc, &ProjectController::fileLoaded);

    pc.openFileAsync(testImgPath);

    QCOMPARE(spyStarted.count(), 1);
    QVERIFY(spyFinished.wait(5000));
    QCOMPARE(spyFinished.count(), 1);
    QCOMPARE(spyLoaded.count(), 1);
    QCOMPARE(doc.atlas().size(), QSize(64, 64));
}

void TestConcurrencyAndSecurity::testInterleavedAsyncOperations()
{
    // Test that launching an async job while another is potentially queued doesn't deadlock
    SpriteDocument doc;
    QImage img(32, 32, QImage::Format_ARGB32);
    img.fill(Qt::magenta);
    doc.setAtlas(img);

    QUndoStack stack;
    ProjectController pc(&doc, &stack);

    QSignalSpy spyFinished(&pc, &ProjectController::processingFinished);

    pc.removeAtlasBackgroundAndRefreshAsync();
    // Immediate new project reset while worker is in flight
    pc.newProject();

    // Worker completes gracefully
    QVERIFY(spyFinished.wait(5000));
}

static bool writeMaliciousZip(const QString &zipPath, const char *entryName, const QByteArray &payload)
{
    const QByteArray targetName(entryName);
    const QByteArray placeholder(targetName.size(), 'x');

    mz_zip_archive zip;
    memset(&zip, 0, sizeof(zip));
    QByteArray nativePath = zipPath.toUtf8();
    if (!mz_zip_writer_init_file(&zip, nativePath.constData(), 0)) {
        return false;
    }
    bool ok = mz_zip_writer_add_mem(&zip, placeholder.constData(), payload.constData(),
                                    static_cast<size_t>(payload.size()), MZ_DEFAULT_COMPRESSION);
    ok = ok && mz_zip_writer_finalize_archive(&zip);
    mz_zip_writer_end(&zip);
    if (!ok) {
        return false;
    }

    // Patch placeholder entry name in both local header and central directory
    // (ZIP filename bytes are outside content CRC-32).
    if (placeholder != targetName) {
        QFile f(zipPath);
        if (!f.open(QIODevice::ReadWrite)) {
            return false;
        }
        QByteArray raw = f.readAll();
        const int replacements = raw.count(placeholder);
        if (replacements < 2) {
            return false;
        }
        raw.replace(placeholder, targetName);
        f.seek(0);
        f.write(raw);
        f.close();
    }
    return true;
}

void TestConcurrencyAndSecurity::testUnpackZipRejectsTraversalAndAbsolutePaths()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    const QString destDir = tempDir.filePath(QStringLiteral("extract"));
    const QString escapedFile = tempDir.filePath(QStringLiteral("escaped.txt"));
    const QByteArray payload("evil");

    const QStringList badEntries = {
        QStringLiteral("../escaped.txt"),
        QStringLiteral("bento/../escaped.txt"),
        QStringLiteral("bento/sub/../../escaped.txt"),
        QStringLiteral("..\\escaped.txt"),
        QStringLiteral("/tmp/bentopack_zip_slip_test.txt"),
        QStringLiteral("C:/evil.txt")
    };

    for (int i = 0; i < badEntries.size(); ++i) {
        const QString zipPath = tempDir.filePath(QStringLiteral("bad_%1.zip").arg(i));
        QVERIFY(writeMaliciousZip(zipPath, badEntries[i].toUtf8().constData(), payload));

        QString err;
        QVERIFY2(!SessionManager::unpackZip(zipPath, destDir, &err), qPrintable(badEntries[i]));
        QVERIFY(!err.isEmpty());
        QVERIFY(!QFile::exists(escapedFile));
        QVERIFY(!QFile::exists(QStringLiteral("/tmp/bentopack_zip_slip_test.txt")));
    }

    // Valid archive still unpacks cleanly
    const QString goodZip = tempDir.filePath(QStringLiteral("good.zip"));
    QVERIFY(writeMaliciousZip(goodZip, "bento/assets/ok.txt", QByteArray("hello")));
    QString err;
    QVERIFY2(SessionManager::unpackZip(goodZip, destDir, &err), qPrintable(err));
    QVERIFY(QFile::exists(destDir + QStringLiteral("/assets/ok.txt")));
}

void TestConcurrencyAndSecurity::testDeserializeRejectsUnsafeAtlasPaths()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    const QString sessionDir = tempDir.filePath(QStringLiteral("session"));
    QDir().mkpath(sessionDir + QStringLiteral("/assets"));

    const QString outsideImgPath = tempDir.filePath(QStringLiteral("secret.png"));
    QImage secret(8, 8, QImage::Format_ARGB32);
    secret.fill(Qt::red);
    QVERIFY(secret.save(outsideImgPath, "PNG"));

    const QStringList badPaths = {
        QStringLiteral("../secret.png"),
        QStringLiteral("assets/../../secret.png"),
        QStringLiteral("..\\secret.png"),
        outsideImgPath,
        QStringLiteral("C:/secret.png")
    };

    for (const QString &badPath : badPaths) {
        QJsonObject atlas;
        atlas[QStringLiteral("file")] = badPath;
        QJsonObject root;
        root[QStringLiteral("format")] = QStringLiteral("BentoPackProject");
        root[QStringLiteral("atlas")] = atlas;

        SpriteDocument doc;
        QString err;
        QVERIFY2(!ProjectManager::deserializeJsonToDocument(QJsonDocument(root).toJson(), doc, sessionDir, nullptr, nullptr, &err),
                 qPrintable(badPath));
        QVERIFY(!err.isEmpty());
        QVERIFY(doc.atlas().isNull());
    }
}

QTEST_MAIN(TestConcurrencyAndSecurity)
#include "test_concurrency_and_security.moc"
