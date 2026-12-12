#include <QtTest>

#include "arrera_core/version.h"

class TestVersion : public QObject
{
    Q_OBJECT
private slots:
    void versionDuProjet()
    {
        QCOMPARE(ArreraCore::version(), QStringLiteral(EXPECTED_VERSION));
    }
};

QTEST_GUILESS_MAIN(TestVersion)
#include "tst_version.moc"
