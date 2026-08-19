QT += core gui widgets testlib xml
CONFIG += c++11 testcase

TARGET = v4l_tests
TEMPLATE = app

include($$PWD/../V4L_Frontend.pri)

HEADERS += \
    test_config.h \
    test_biquad.h \
    test_style.h

SOURCES += main_tests.cpp

INCLUDEPATH += $$PWD/..
