#include <QtTest>
#include <QApplication>

#include "test_config.h"
#include "test_biquad.h"
#include "test_style.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    int status = 0;

    {
        TestConfig tc;
        status |= QTest::qExec(&tc, argc, argv);
    }
    {
        TestBiquad tb;
        status |= QTest::qExec(&tb, argc, argv);
    }
    {
        TestStyle ts;
        status |= QTest::qExec(&ts, argc, argv);
    }

    return status;
}
