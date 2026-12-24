#include "AccountListLogic.h"

#include <QChar>
#include <QCoreApplication>
#include <QTextCodec>

#include <algorithm>
#include <initializer_list>

namespace AccountListLogic
{
int indexOf(const QStringList& emails, const QString& email)
{
    for (int i = 0; i < emails.size(); ++i)
    {
        if (QString::compare(emails.at(i), email, Qt::CaseInsensitive) == 0)
        {
            return i;
        }
    }
    return -1;
}

void insertByFileNeighbors(QStringList& stored, const QStringList& fileOrder, const QString& email)
{
    const int fileIndex = indexOf(fileOrder, email);
    if (fileIndex < 0)
    {
        stored.append(email);
        return;
    }

    for (int i = fileIndex - 1; i >= 0; --i)
    {
        const int at = indexOf(stored, fileOrder.at(i));
        if (at >= 0)
        {
            stored.insert(at + 1, email);
            return;
        }
    }
    for (int i = fileIndex + 1; i < fileOrder.size(); ++i)
    {
        const int at = indexOf(stored, fileOrder.at(i));
        if (at >= 0)
        {
            stored.insert(at, email);
            return;
        }
    }
    stored.append(email);
}

MenuWindow menuWindow(int total, int activeIndex, int limit)
{
    MenuWindow window;
    window.count = std::min(total, limit);
    if (activeIndex >= 0 && activeIndex < total && total > limit)
    {
        const int side = limit / 2;
        int before = std::min(side, activeIndex);
        const int after = std::min(limit - 1 - before, total - activeIndex - 1);
        if (before + after + 1 < limit)
        {
            before = std::min(activeIndex, limit - 1 - after);
        }
        window.start = activeIndex - before;
        window.count = before + 1 + after;
    }
    return window;
}

QStringList sortedByFreeSpace(const QStringList& emails, const AccountStorageMap& storage)
{
    QStringList sorted = emails;
    std::stable_sort(sorted.begin(),
                     sorted.end(),
                     [&storage](const QString& left, const QString& right)
                     {
                         const auto leftFound = storage.constFind(left);
                         const auto rightFound = storage.constFind(right);
                         const bool leftKnown = leftFound != storage.constEnd();
                         const bool rightKnown = rightFound != storage.constEnd();
                         if (leftKnown != rightKnown)
                         {
                             return leftKnown;
                         }
                         if (!leftKnown)
                         {
                             return false;
                         }
                         return leftFound->freeSpace() > rightFound->freeSpace();
                     });
    return sorted;
}

QString nextWithFreeSpace(const QStringList& emails,
                          const QString& current,
                          const AccountStorageMap& storage,
                          long long minimumFree,
                          const std::function<bool(const QString&)>& usable)
{
    const int total = emails.size();
    const int start = indexOf(emails, current);
    // With no current account, start from the top of the list. Otherwise skip current itself.
    const int steps = start >= 0 ? total - 1 : total;
    for (int step = 1; step <= steps; ++step)
    {
        const QString& email = emails.at((start + step) % total);
        const auto found = storage.constFind(email);
        if (found != storage.constEnd() && found->freeSpace() >= minimumFree &&
            (!usable || usable(email)))
        {
            return email;
        }
    }
    return QString();
}

QString decodeText(const QByteArray& bytes)
{
    const auto startsWith = [&bytes](std::initializer_list<unsigned char> mark)
    {
        if (bytes.size() < static_cast<int>(mark.size()))
        {
            return false;
        }
        int at = 0;
        for (const unsigned char byte: mark)
        {
            if (static_cast<unsigned char>(bytes.at(at++)) != byte)
            {
                return false;
            }
        }
        return true;
    };

    QString text;
    if (startsWith({0xEF, 0xBB, 0xBF}))
    {
        text = QString::fromUtf8(bytes.constData() + 3, bytes.size() - 3);
    }
    else if (startsWith({0xFF, 0xFE}) || startsWith({0xFE, 0xFF}))
    {
        const bool littleEndian = static_cast<unsigned char>(bytes.at(0)) == 0xFF;
        const int units = (bytes.size() - 2) / 2;
        text.reserve(units);
        for (int unit = 0; unit < units; ++unit)
        {
            const auto first = static_cast<unsigned char>(bytes.at(2 + unit * 2));
            const auto second = static_cast<unsigned char>(bytes.at(3 + unit * 2));
            const ushort code = littleEndian ? static_cast<ushort>(first | (second << 8)) :
                                               static_cast<ushort>((first << 8) | second);
            text.append(QChar(code));
        }
    }
    else
    {
        QTextCodec::ConverterState state;
        const QTextCodec* utf8 = QTextCodec::codecForName("UTF-8");
        if (utf8)
        {
            text = utf8->toUnicode(bytes.constData(), bytes.size(), &state);
        }
        if (!utf8 || state.invalidChars > 0 || state.remainingChars > 0)
        {
            text = QString::fromLocal8Bit(bytes);
        }
    }

    while (text.startsWith(QChar(0xFEFF)))
    {
        text.remove(0, 1);
    }
    return text;
}

ImportLine parseImportLine(const QString& rawLine)
{
    ImportLine result;
    const QString line = rawLine.trimmed();
    if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
    {
        return result;
    }

    // Split on the first colon only: passwords may contain colons.
    const int separator = line.indexOf(QLatin1Char(':'));
    if (separator <= 0)
    {
        result.kind = ImportLine::NotAnAccount;
        return result;
    }

    result.email = line.left(separator).trimmed();
    const QString password = line.mid(separator + 1);
    if (password.trimmed().isEmpty())
    {
        result.kind = ImportLine::NoPassword;
        return result;
    }
    if (!result.email.contains(QLatin1Char('@')))
    {
        result.kind = ImportLine::NotAnEmail;
        return result;
    }

    result.kind = ImportLine::Account;
    result.password = password;
    return result;
}

QString snapshotAge(qint64 updatedSecs, qint64 nowSecs)
{
    constexpr qint64 hour = 60 * 60;
    constexpr qint64 day = 24 * hour;
    const qint64 age = nowSecs - updatedSecs;
    if (updatedSecs <= 0 || age < hour)
    {
        return QString();
    }
    if (age < day)
    {
        return QCoreApplication::translate("AccountSwitcher", "%1 h ago").arg(age / hour);
    }
    return QCoreApplication::translate("AccountSwitcher", "%1 d ago").arg(age / day);
}
}
