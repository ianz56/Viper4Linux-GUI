#ifndef TEST_STYLE_H
#define TEST_STYLE_H

#include <QtTest>
#include <QPalette>
#include "misc/stylehelper.h"

class TestStyle : public QObject
{
    Q_OBJECT

private slots:
    void testIsDarkDetection()
    {
        // Test dark palette
        QPalette darkPalette;
        darkPalette.setColor(QPalette::Window, QColor(30, 30, 30));
        darkPalette.setColor(QPalette::WindowText, QColor(240, 240, 240));
        QVERIFY(StyleHelper::isDark(darkPalette) == true);

        // Test light palette
        QPalette lightPalette;
        lightPalette.setColor(QPalette::Window, QColor(245, 245, 245));
        lightPalette.setColor(QPalette::WindowText, QColor(20, 20, 20));
        QVERIFY(StyleHelper::isDark(lightPalette) == false);
    }

    void testColorStyleTable()
    {
        auto table = ColorStyleProvider::TABLE();
        QVERIFY(table.contains("black"));
        QVERIFY(table.contains("white"));
        QVERIFY(table.contains("blue"));
        QVERIFY(table.contains("darkblue"));
        QVERIFY(table.contains("gray"));

        // Verify black style has useWhiteIcons = true
        QCOMPARE(table["black"].useWhiteIcons, true);
        // Verify white style has useWhiteIcons = false
        QCOMPARE(table["white"].useWhiteIcons, false);
    }

    void testColorStyleConstruction()
    {
        ColorStyle cs(true, QColor(40, 40, 40), QColor(30, 30, 30), Qt::white);
        QCOMPARE(cs.useWhiteIcons, true);
        QCOMPARE(cs.base, QColor(40, 40, 40));
        QCOMPARE(cs.background, QColor(30, 30, 30));
        QCOMPARE(cs.foreground, QColor(Qt::white));
    }
};

#endif // TEST_STYLE_H
