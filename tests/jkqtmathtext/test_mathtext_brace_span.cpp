#include "jkqtmathtext/jkqtmathtext.h"
#include <QtTest>

class TestBraceSpan : public QObject {
    Q_OBJECT
private slots:
    void render_data() {
        QTest::addColumn<QString>("command");
        QTest::newRow("overbrace") << QStringLiteral("overbrace");
        QTest::newRow("underbrace") << QStringLiteral("underbrace");
    }

    void render() {
        QFETCH(QString, command);
        JKQTMathText math;
        math.setFontPointSize(32);
        int referenceWidth = 0;
        for (const QString& label : {QStringLiteral("i"), QStringLiteral("abcdefghij")}) {
            // White text on a white background leaves only the brace visible.
            QVERIFY(math.parse(QStringLiteral("$\\%1{\\textcolor{white}{xx}}{\\textcolor{white}{%2}}$").arg(command, label)));
            const QImage image = math.drawIntoImage(false, Qt::white, 10);
            QRect brace;
            for (int y = 0; y < image.height(); ++y) {
                for (int x = 0; x < image.width(); ++x) {
                    if (qGray(image.pixel(x, y)) < 160) brace |= QRect(x, y, 1, 1);
                }
            }
            QVERIFY(!brace.isEmpty());
            QVERIFY(qAbs(brace.center().x() - image.rect().center().x()) <= 2);
            if (referenceWidth == 0) referenceWidth = brace.width();
            else QVERIFY(qAbs(brace.width() - referenceWidth) <= 2);
        }
    }
};

QTEST_MAIN(TestBraceSpan)
#include "test_mathtext_brace_span.moc"
