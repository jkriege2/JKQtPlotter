#include <QtTest>
#include "jkqtmathtext/jkqtmathtext.h"

class LogicalOperatorsTest : public QObject
{
    Q_OBJECT
private slots:
    void logicalOperators_data()
    {
        QTest::addColumn<QString>("command");
        QTest::addColumn<QString>("canonical");
        QTest::addColumn<QString>("entity");
        QTest::newRow("and") << "land" << "wedge" << "&wedge;";
        QTest::newRow("or") << "lor" << "vee" << "&vee;";
        QTest::newRow("intersection") << "cap" << "cap" << "&cap;";
        QTest::newRow("union") << "cup" << "cup" << "&cup;";
    }

    void logicalOperators()
    {
        QFETCH(QString, command);
        QFETCH(QString, canonical);
        QFETCH(QString, entity);
        JKQTMathText math;
        QVERIFY(math.parse("$P\\" + command + " Q$"));
        QVERIFY(math.getErrorList().isEmpty());
        QVERIFY(math.toHtml().contains(entity));
        const QImage rendered = math.drawIntoImage();
        QVERIFY(!rendered.isNull());
        QVERIFY(math.parse("$P\\" + canonical + " Q$"));
        QCOMPARE(rendered, math.drawIntoImage());
    }
};

QTEST_MAIN(LogicalOperatorsTest)
#include "test_mathtext_logical_operators.moc"
