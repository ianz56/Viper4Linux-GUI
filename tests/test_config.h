#ifndef TEST_CONFIG_H
#define TEST_CONFIG_H

#include <QtTest>
#include "config/container.h"
#include "config/io.h"
#include "config/appconfigwrapper.h"

class TestConfig : public QObject
{
    Q_OBJECT

private slots:
    void testContainerBasic()
    {
        ConfigContainer container;
        container.setValue("audio.bass.enable", true);
        container.setValue("audio.bass.gain", 6);
        container.setValue("audio.bass.mode", QString("Natural"));

        QCOMPARE(container.getBool("audio.bass.enable"), true);
        QCOMPARE(container.getInt("audio.bass.gain"), 6);
        QCOMPARE(container.getString("audio.bass.mode"), QString("Natural"));
        QCOMPARE(container.getBool("audio.nonexistent", true, false), false);
    }

    void testContainerParsing()
    {
        QString confContent =
            "# Viper4Linux Configuration\n"
            "audio.bass.enable = true\n"
            "audio.bass.gain = 8\n"
            "audio.bass.mode = \"Natural\"\n"
            "audio.clarity.enable = false\n";

        auto map = ConfigIO::readString(confContent);
        ConfigContainer container;
        container.setConfigMap(map);

        QCOMPARE(container.getBool("audio.bass.enable"), true);
        QCOMPARE(container.getInt("audio.bass.gain"), 8);
        QCOMPARE(container.getString("audio.bass.mode"), QString("\"Natural\""));
        QCOMPARE(container.getBool("audio.clarity.enable"), false);
    }

    void testConfigIO()
    {
        QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        QString filePath = tempDir.filePath("test_audio.conf");
        QMap<QString, QVariant> originalMap;
        originalMap["v4l.master.enable"] = "true";
        originalMap["v4l.preset.name"] = "Default";
        originalMap["v4l.volume.gain"] = "0";

        ConfigIO::writeFile(filePath, originalMap);
        QVERIFY(QFile::exists(filePath));

        auto readMap = ConfigIO::readFile(filePath);
        QCOMPARE(readMap.value("v4l.master.enable").toString(), QString("true"));
        QCOMPARE(readMap.value("v4l.preset.name").toString(), QString("Default"));
    }

    void testAppConfigDefaults()
    {
        AppConfigWrapper wrapper;
        // Default theme should be "default" or empty (System Default)
        QString theme = wrapper.getTheme();
        QVERIFY(theme == "default" || theme.isEmpty());

        // Default color palette should be "default"
        QString palette = wrapper.getColorpalette();
        QCOMPARE(palette, QString("default"));
    }
};

#endif // TEST_CONFIG_H
