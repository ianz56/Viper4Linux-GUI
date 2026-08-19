#ifndef TEST_BIQUAD_H
#define TEST_BIQUAD_H

#include <QtTest>
#include "misc/biquad.h"
#include "misc/mathfunctions.h"
#include <complex>

class TestBiquad : public QObject
{
    Q_OBJECT

private slots:
    void testBiquadPeaking()
    {
        biquad filter;
        filter.refreshFilter(1, biquad::PEAKING, 6.0, 1000.0, 48000.0, 1.414, false);

        // Evaluate transfer function at DC (z = 1 + 0j)
        std::complex<double> z_dc(1.0, 0.0);
        std::complex<double> resp_dc = filter.evaluateTransfer(z_dc);
        // At DC, peaking filter should have ~1.0 magnitude (0 dB)
        QVERIFY(std::abs(std::abs(resp_dc) - 1.0) < 0.1);

        // Evaluate transfer function at Nyquist (z = -1 + 0j)
        std::complex<double> z_nyquist(-1.0, 0.0);
        std::complex<double> resp_nyquist = filter.evaluateTransfer(z_nyquist);
        QVERIFY(std::abs(std::abs(resp_nyquist) - 1.0) < 0.1);
    }

    void testBiquadHighShelf()
    {
        biquad filter;
        double gainDb = 6.0;
        filter.refreshFilter(2, biquad::HIGH_SHELF, gainDb, 2000.0, 48000.0, 1.0, true);

        // At high frequencies (Nyquist), gain should approach 10^(6/20) ~ 1.995
        std::complex<double> z_nyquist(-1.0, 0.0);
        std::complex<double> resp_nyquist = filter.evaluateTransfer(z_nyquist);
        double expectedGain = std::pow(10.0, gainDb / 20.0);
        QVERIFY(std::abs(std::abs(resp_nyquist) - expectedGain) < 0.2);
    }

    void testMathFunctionsEqGain()
    {
        QString gain0 = MathFunctions::buildEqGainString(0);
        QCOMPARE(gain0, QString("0.00dB"));

        QString gain600 = MathFunctions::buildEqGainString(600);
        QCOMPARE(gain600, QString("6.00dB"));

        QString gainNeg350 = MathFunctions::buildEqGainString(-350);
        QCOMPARE(gainNeg350, QString("-3.50dB"));
    }

    void testMathFunctionsCompressor()
    {
        QString threshStr = MathFunctions::buildCompressorUnitString(0, 50.0f);
        QVERIFY(threshStr.contains("dB"));

        QString ratioStr = MathFunctions::buildCompressorUnitString(1, 100.0f);
        QCOMPARE(ratioStr, QString("\u221E:1"));
    }
};

#endif // TEST_BIQUAD_H
