#include "RestartHandshake.h"

#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace {
bool isRestartPidOption(const QString& argument) {
    return argument == QLatin1String("--restart-pid") || argument == QLatin1String("-restart-pid")
        || argument.startsWith(QLatin1String("--restart-pid=")) || argument.startsWith(QLatin1String("-restart-pid="));
}
}

namespace RestartHandshake {
QStringList argumentsWithParent(const QStringList& arguments, qint64 parentPid) {
    QStringList result;
    if (parentPid > 0) result << QStringLiteral("--restart-pid") << QString::number(parentPid);
    bool optionsEnded = false;
    for (int i = 0; i < arguments.size(); ++i) {
        const auto& argument = arguments[i];
        if (!optionsEnded && argument == QLatin1String("--")) {
            optionsEnded = true;
            result << argument;
            continue;
        }
        if (!optionsEnded && isRestartPidOption(argument)) {
            if (!argument.contains(QLatin1Char('=')) && i + 1 < arguments.size()) ++i;
            continue;
        }
        result << argument;
    }
    return result;
}

void waitForParent(const QString& pidText) {
#ifdef Q_OS_WIN
    bool valid = false;
    const auto pid = pidText.toUInt(&valid);
    if (!valid || pid == 0 || pid == GetCurrentProcessId()) return;
    const HANDLE parent = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!parent) return;
    // Normal teardown is bounded by the native close contract. The cap keeps a
    // stuck parent from leaving an invisible replacement process forever.
    WaitForSingleObject(parent, 10000);
    CloseHandle(parent);
#else
    Q_UNUSED(pidText);
#endif
}
}
