#include "jkqtmathtext/jkqtmathtext.h"
#include <QtTest>

class TestAnnotationOrder : public QObject {
    Q_OBJECT
private slots:
    void render_data() {
        QTest::addColumn<QString>("command");
        QTest::addColumn<bool>("above");
        QTest::newRow("overset") << QStringLiteral("overset") << true;
        QTest::newRow("underset") << QStringLiteral("underset") << false;
    }

    void render() {
        QFETCH(QString, command);
        QFETCH(bool, above);
        JKQTMathText math;
        math.setFontPointSize(32);
        QVERIFY(math.parse(QStringLiteral("$\\%1{\\textcolor{red}{X}}{\\textcolor{blue}{X}}$").arg(command)));
        const QImage image = math.drawIntoImage(false, Qt::white, 10);
        QRect annotation, base;
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                const QRgb pixel = image.pixel(x, y);
                if (qRed(pixel) - qBlue(pixel) > 64) annotation |= QRect(x, y, 1, 1);
                if (qBlue(pixel) - qRed(pixel) > 64) base |= QRect(x, y, 1, 1);
            }
        }
        QVERIFY(!annotation.isEmpty() && !base.isEmpty());
        QVERIFY(above ? annotation.bottom() < base.top() : annotation.top() > base.bottom());
        QVERIFY(annotation.height() < base.height());
    }
};

QTEST_MAIN(TestAnnotationOrder)
#include "test_mathtext_annotation_order.moc"
