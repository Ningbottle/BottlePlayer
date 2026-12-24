#pragma once
#include <QString>
#include <QStringList>

namespace RestartHandshake {
QStringList argumentsWithParent(const QStringList& arguments, qint64 parentPid);
void waitForParent(const QString& pidText);
}
