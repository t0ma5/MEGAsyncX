#include "AccountListLogic.h"

#include <QtTest>

namespace
{
AccountStorage storage(long long used, long long total, qint64 updatedSecs = 0)
{
    AccountStorage account;
    account.used = used;
    account.total = total;
    account.updatedSecs = updatedSecs;
    return account;
}
}

class TestAccountListLogic: public QObject
{
    Q_OBJECT

private slots:
    void indexOfIgnoresCase()
    {
        const QStringList emails{QStringLiteral("a@x.com"), QStringLiteral("B@x.com")};
        QCOMPARE(AccountListLogic::indexOf(emails, QStringLiteral("b@X.com")), 1);
        QCOMPARE(AccountListLogic::indexOf(emails, QStringLiteral("c@x.com")), -1);
        QCOMPARE(AccountListLogic::indexOf(emails, QString()), -1);
    }

    void insertAfterEarlierFileNeighbor()
    {
        QStringList stored{QStringLiteral("a"), QStringLiteral("z")};
        const QStringList file{QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")};
        AccountListLogic::insertByFileNeighbors(stored, file, QStringLiteral("b"));
        QCOMPARE(stored, (QStringList{QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("z")}));
    }

    void insertBeforeLaterFileNeighbor()
    {
        QStringList stored{QStringLiteral("x"), QStringLiteral("c")};
        const QStringList file{QStringLiteral("b"), QStringLiteral("c")};
        AccountListLogic::insertByFileNeighbors(stored, file, QStringLiteral("b"));
        QCOMPARE(stored, (QStringList{QStringLiteral("x"), QStringLiteral("b"), QStringLiteral("c")}));
    }

    void insertWithoutNeighborAppends()
    {
        QStringList stored{QStringLiteral("x")};
        const QStringList file{QStringLiteral("b")};
        AccountListLogic::insertByFileNeighbors(stored, file, QStringLiteral("b"));
        QCOMPARE(stored, (QStringList{QStringLiteral("x"), QStringLiteral("b")}));
    }

    void menuWindow_data()
    {
        QTest::addColumn<int>("total");
        QTest::addColumn<int>("active");
        QTest::addColumn<int>("start");
        QTest::addColumn<int>("count");

        QTest::newRow("short list") << 4 << 2 << 0 << 4;
        QTest::newRow("no active") << 30 << -1 << 0 << 10;
        QTest::newRow("active first") << 30 << 0 << 0 << 10;
        QTest::newRow("active middle") << 30 << 15 << 10 << 10;
        QTest::newRow("active last") << 30 << 29 << 20 << 10;
        QTest::newRow("active near end") << 30 << 27 << 20 << 10;
        QTest::newRow("exactly limit") << 10 << 9 << 0 << 10;
        QTest::newRow("empty") << 0 << -1 << 0 << 0;
    }

    void menuWindow()
    {
        QFETCH(int, total);
        QFETCH(int, active);
        QFETCH(int, start);
        QFETCH(int, count);

        const auto window = AccountListLogic::menuWindow(total, active, 10);
        QCOMPARE(window.start, start);
        QCOMPARE(window.count, count);
        if (active >= 0)
        {
            QVERIFY(active >= window.start && active < window.start + window.count);
        }
    }

    void sortByFreeSpaceKeepsUnknownLast()
    {
        const QStringList emails{QStringLiteral("unknown1"),
                                 QStringLiteral("small"),
                                 QStringLiteral("unknown2"),
                                 QStringLiteral("big")};
        AccountStorageMap map;
        map.insert(QStringLiteral("small"), storage(19, 20));
        map.insert(QStringLiteral("big"), storage(5, 20));
        QCOMPARE(AccountListLogic::sortedByFreeSpace(emails, map),
                 (QStringList{QStringLiteral("big"),
                              QStringLiteral("small"),
                              QStringLiteral("unknown1"),
                              QStringLiteral("unknown2")}));
    }

    void nextWithFreeSpaceWrapsAndSkipsCurrent()
    {
        const QStringList emails{QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")};
        AccountStorageMap map;
        map.insert(QStringLiteral("a"), storage(0, 100));
        map.insert(QStringLiteral("b"), storage(0, 100));
        map.insert(QStringLiteral("c"), storage(95, 100));

        QCOMPARE(AccountListLogic::nextWithFreeSpace(emails, QStringLiteral("b"), map, 10),
                 QStringLiteral("a"));
        QCOMPARE(AccountListLogic::nextWithFreeSpace(emails, QStringLiteral("a"), map, 10),
                 QStringLiteral("b"));
        QCOMPARE(AccountListLogic::nextWithFreeSpace(emails, QString(), map, 10),
                 QStringLiteral("a"));
    }

    void nextWithFreeSpaceFollowsSortedOrder()
    {
        const QStringList emails{QStringLiteral("small"),
                                 QStringLiteral("current"),
                                 QStringLiteral("big")};
        AccountStorageMap map;
        map.insert(QStringLiteral("small"), storage(80, 100));
        map.insert(QStringLiteral("current"), storage(50, 100));
        map.insert(QStringLiteral("big"), storage(0, 100));

        const QStringList sorted = AccountListLogic::sortedByFreeSpace(emails, map);
        QCOMPARE(AccountListLogic::nextWithFreeSpace(emails, QStringLiteral("current"), map, 10),
                 QStringLiteral("big"));
        QCOMPARE(AccountListLogic::nextWithFreeSpace(sorted, QStringLiteral("current"), map, 10),
                 QStringLiteral("small"));
    }

    void nextWithFreeSpaceFindsNothing()
    {
        const QStringList emails{QStringLiteral("a"), QStringLiteral("b")};
        AccountStorageMap map;
        map.insert(QStringLiteral("a"), storage(0, 100));
        map.insert(QStringLiteral("b"), storage(99, 100));
        QVERIFY(AccountListLogic::nextWithFreeSpace(emails, QStringLiteral("a"), map, 10).isEmpty());
        QVERIFY(AccountListLogic::nextWithFreeSpace(QStringList(), QString(), map, 10).isEmpty());
    }

    void nextWithFreeSpaceSkipsUnusable()
    {
        const QStringList emails{QStringLiteral("a"),
                                 QStringLiteral("b"),
                                 QStringLiteral("full"),
                                 QStringLiteral("c")};
        AccountStorageMap map;
        map.insert(QStringLiteral("a"), storage(0, 100));
        map.insert(QStringLiteral("b"), storage(0, 100));
        map.insert(QStringLiteral("full"), storage(99, 100));
        map.insert(QStringLiteral("c"), storage(0, 100));

        QStringList asked;
        const auto notB = [&asked](const QString& email)
        {
            asked.append(email);
            return email != QStringLiteral("b");
        };
        QCOMPARE(AccountListLogic::nextWithFreeSpace(emails, QStringLiteral("a"), map, 10, notB),
                 QStringLiteral("c"));
        // The check reads the settings file, so it must only run for accounts with free space.
        QCOMPARE(asked, (QStringList{QStringLiteral("b"), QStringLiteral("c")}));

        const auto none = [](const QString&)
        {
            return false;
        };
        QVERIFY(AccountListLogic::nextWithFreeSpace(emails, QStringLiteral("a"), map, 10, none)
                    .isEmpty());
    }

    void decodeText_data()
    {
        QTest::addColumn<QByteArray>("bytes");
        QTest::addColumn<QString>("expected");

        const QString accented = QStringLiteral("p") + QChar(0x00E4) + QStringLiteral("ss");
        const QString cyrillic = QString(QChar(0x043F)) + QChar(0x0430);

        QTest::newRow("empty") << QByteArray() << QString();
        QTest::newRow("ascii") << QByteArray("a@x.com:pw") << QStringLiteral("a@x.com:pw");
        QTest::newRow("utf-8") << accented.toUtf8() << accented;
        QTest::newRow("utf-8 cyrillic") << cyrillic.toUtf8() << cyrillic;
        QTest::newRow("utf-8 with BOM") << QByteArray::fromHex("efbbbf") + accented.toUtf8()
                                        << accented;
        QTest::newRow("utf-16 LE") << QByteArray::fromHex("fffe7000e400") << accented.left(2);
        QTest::newRow("utf-16 BE") << QByteArray::fromHex("feff007000e4") << accented.left(2);

        // Files exported by older builds use the Windows code page.
        const QByteArray legacy = QByteArray::fromHex("70e47373");
        QTest::newRow("legacy code page") << legacy << QString::fromLocal8Bit(legacy);
        // Ends in the middle of a UTF-8 sequence, so it is not UTF-8 either.
        const QByteArray truncated = QByteArray::fromHex("70c3");
        QTest::newRow("truncated utf-8") << truncated << QString::fromLocal8Bit(truncated);
    }

    void decodeText()
    {
        QFETCH(QByteArray, bytes);
        QFETCH(QString, expected);
        QCOMPARE(AccountListLogic::decodeText(bytes), expected);
    }

    void parseImportLine_data()
    {
        using Line = AccountListLogic::ImportLine;
        QTest::addColumn<QString>("raw");
        QTest::addColumn<int>("kind");
        QTest::addColumn<QString>("email");
        QTest::addColumn<QString>("password");

        const QString email = QStringLiteral("a@x.com");
        QTest::newRow("plain") << QStringLiteral("a@x.com:pw") << int(Line::Account) << email
                               << QStringLiteral("pw");
        QTest::newRow("colons in password")
            << QStringLiteral("a@x.com:p:w:") << int(Line::Account) << email
            << QStringLiteral("p:w:");
        QTest::newRow("windows line end")
            << QStringLiteral("a@x.com:pw\r") << int(Line::Account) << email
            << QStringLiteral("pw");
        QTest::newRow("spaces around line and email")
            << QStringLiteral("  a@x.com :pw  ") << int(Line::Account) << email
            << QStringLiteral("pw");
        QTest::newRow("space at start of password")
            << QStringLiteral("a@x.com: pw") << int(Line::Account) << email
            << QStringLiteral(" pw");
        QTest::newRow("empty") << QString() << int(Line::Ignored) << QString() << QString();
        QTest::newRow("blank") << QStringLiteral(" \t\r") << int(Line::Ignored) << QString()
                               << QString();
        QTest::newRow("comment") << QStringLiteral("  # a@x.com:pw") << int(Line::Ignored)
                                 << QString() << QString();
    }

    void parseImportLine()
    {
        QFETCH(QString, raw);
        QFETCH(int, kind);
        QFETCH(QString, email);
        QFETCH(QString, password);

        const auto line = AccountListLogic::parseImportLine(raw);
        QCOMPARE(int(line.kind), kind);
        QCOMPARE(line.email, email);
        QCOMPARE(line.password, password);
    }

    void parseImportLineRejects()
    {
        using Line = AccountListLogic::ImportLine;
        QCOMPARE(int(AccountListLogic::parseImportLine(QStringLiteral("a@x.com")).kind),
                 int(Line::NotAnAccount));
        QCOMPARE(int(AccountListLogic::parseImportLine(QStringLiteral(":pw")).kind),
                 int(Line::NotAnAccount));

        // The import report names the email in these two cases.
        const auto noPassword = AccountListLogic::parseImportLine(QStringLiteral("a@x.com:"));
        QCOMPARE(int(noPassword.kind), int(Line::NoPassword));
        QCOMPARE(noPassword.email, QStringLiteral("a@x.com"));
        const auto notAnEmail = AccountListLogic::parseImportLine(QStringLiteral("alice:pw"));
        QCOMPARE(int(notAnEmail.kind), int(Line::NotAnEmail));
        QCOMPARE(notAnEmail.email, QStringLiteral("alice"));
    }

    void freeSpaceNeverNegative()
    {
        QCOMPARE(storage(30, 20).freeSpace(), 0LL);
    }

    void snapshotAge()
    {
        const qint64 now = 1000000;
        QVERIFY(AccountListLogic::snapshotAge(0, now).isEmpty());
        QVERIFY(AccountListLogic::snapshotAge(now - 59 * 60, now).isEmpty());
        QCOMPARE(AccountListLogic::snapshotAge(now - 5 * 3600, now), QStringLiteral("5 h ago"));
        QCOMPARE(AccountListLogic::snapshotAge(now - 3 * 86400, now), QStringLiteral("3 d ago"));
    }
};

QTEST_GUILESS_MAIN(TestAccountListLogic)
#include "tst_AccountListLogic.moc"
