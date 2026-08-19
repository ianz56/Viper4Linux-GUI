/*
 *  This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.

    ThePBone <tim.schneeberger(at)outlook.de> (c) 2020

    Design inspired by
    https://github.com/vipersaudio/viper4android_fx
*/

#include "liquidequalizerwidget.h"
#include <QLinearGradient>
#include <QPainterPath>
#include <QDebug>

#include <QPainter>
#include <QPaintEvent>
#include <QTimer>
#include <QVariantAnimation>

using namespace std;

LiquidEqualizerWidget::LiquidEqualizerWidget(QWidget *parent)
    : QWidget(parent)
{
    for (int i = 0; i < BANDS_NUM;i++) {
        anim[i] = new QVariantAnimation(this);
    }
    connect(this,&LiquidEqualizerWidget::redrawRequired,[this](){
        repaint();
    });
}

LiquidEqualizerWidget::~LiquidEqualizerWidget()
{
}
void LiquidEqualizerWidget::mouseDoubleClickEvent(QMouseEvent *event){
    float y = (float)event->y() / (float)height();
    if(y < 0 || y > 1) return;

    float dB = reverseProjectY(y);
    setBand(getIndexUnderMouse(event->x()),dB,false);
}

int LiquidEqualizerWidget::getAnimationDuration() const
{
    return mAnimationDuration;
}

void LiquidEqualizerWidget::setAnimationDuration(int animationDuration)
{
    mAnimationDuration = animationDuration;
}

QColor LiquidEqualizerWidget::getAccentColor() const
{
    return mAccentColor;
}

void LiquidEqualizerWidget::setAccentColor(const QColor &accentColor)
{
    mAccentColor = accentColor;
    emit redrawRequired();
}

bool LiquidEqualizerWidget::getAlwaysDrawHandles() const
{
    return mAlwaysDrawHandles;
}

void LiquidEqualizerWidget::setAlwaysDrawHandles(bool alwaysDrawHandles)
{
    mAlwaysDrawHandles = alwaysDrawHandles;
    emit redrawRequired();
}

bool LiquidEqualizerWidget::getGridVisible() const
{
    return mGridVisible;
}

void LiquidEqualizerWidget::setGridVisible(bool gridVisible)
{
    mGridVisible = gridVisible;
    emit redrawRequired();
}

void LiquidEqualizerWidget::mousePressEvent(QMouseEvent *event){
    Q_UNUSED(event)
    mHoldDown = true;
}
void LiquidEqualizerWidget::mouseReleaseEvent(QMouseEvent *event){
    Q_UNUSED(event)
    mHoldDown = false;
    emit bandsUpdated();
    emit mouseReleased();
    repaint();
}
void LiquidEqualizerWidget::mouseMoveEvent(QMouseEvent *event){
    if(mHoldDown){
        float y = (float)event->y() / (float)height();
        if(y < 0 || y > 1) return;

        float dB = reverseProjectY(y);
        setBand(getIndexUnderMouse(event->x()),dB,false,true);
    }
}
void LiquidEqualizerWidget::keyPressEvent(QKeyEvent *event) {
    QPoint point = this->mapFromGlobal(QCursor::pos());
    int index = getIndexUnderMouse(point.x());

    QRect widgetRect = this->geometry();
    widgetRect.moveTopLeft(this->parentWidget()->mapToGlobal(widgetRect.topLeft()));
    if (widgetRect.contains(QCursor::pos())) {
        mHoldDown = true;

        if(mKey_LastMousePos != QCursor::pos())
            mKey_CurrentIndex = index;

        if(event->key() == Qt::Key::Key_Up){
            float cur = getBand(mKey_CurrentIndex);
            setBand(mKey_CurrentIndex,cur >= 12.0 ? 12.0 : cur + 0.5,false,true);
            emit bandsUpdated();
        } else if(event->key() == Qt::Key::Key_Down){
            float cur = getBand(mKey_CurrentIndex);
            setBand(mKey_CurrentIndex,cur <= -12.0 ? -12.0 : cur - 0.5,false,true);
            emit bandsUpdated();
        } else if(event->key() == Qt::Key::Key_Left && mKey_LastMousePos == QCursor::pos()){
            if(mKey_CurrentIndex > 0)
                mKey_CurrentIndex--;
            setBand(mKey_CurrentIndex,getBand(mKey_CurrentIndex),false,true);
        }
        else if(event->key() == Qt::Key::Key_Right && mKey_LastMousePos == QCursor::pos()){
            if(mKey_CurrentIndex < BANDS_NUM)
                mKey_CurrentIndex++;
            setBand(mKey_CurrentIndex,getBand(mKey_CurrentIndex),false,true);
        }
    }
    mKey_LastMousePos = QCursor::pos();
}
void LiquidEqualizerWidget::keyReleaseEvent(QKeyEvent *event){
    Q_UNUSED(event)
    QPoint point = this->mapFromGlobal(QCursor::pos());
    int index = getIndexUnderMouse(point.x());

    if(index == mKey_CurrentIndex){
        mHoldDown = false;
        repaint();
    }
}
void LiquidEqualizerWidget::paintEvent(QPaintEvent* event){
    Q_UNUSED(event)
    mWidth = this->width();
    mHeight = this->height();

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    QPainterPath frequencyResponse;
    double gain = pow(10, mLevels[0] / 20.0);

    for (int i = 0; i < BANDS_NUM - 1; i++) {
        double frequency = 15.625 * pow(2.0, i + 0.65);
        double diff = mLevels[i + 1] - mLevels[i];
        biquads[i].refreshFilter(i, biquad::HIGH_SHELF, diff, frequency * 2, SAMPLING_RATE, 1, true);
    }

    for (int i = 0; i < 256; i++) {
        double frequency = reverseProjectX(i / 255.0);
        double omega = frequency / SAMPLING_RATE * M_PI * 2;
        complex<double> z0 = complex<double>(cos(omega), sin(omega));

        complex<double> z2 = biquads[0].evaluateTransfer(z0);
        complex<double> z3 = biquads[1].evaluateTransfer(z0);
        complex<double> z4 = biquads[2].evaluateTransfer(z0);
        complex<double> z5 = biquads[3].evaluateTransfer(z0);
        complex<double> z6 = biquads[4].evaluateTransfer(z0);
        complex<double> z7 = biquads[5].evaluateTransfer(z0);
        complex<double> z8 = biquads[6].evaluateTransfer(z0);
        complex<double> z9 = biquads[7].evaluateTransfer(z0);
        complex<double> z10 = biquads[8].evaluateTransfer(z0);

        double decibel = lin2dB(
                    gain * abs(z2) * abs(z3) * abs(z4) * abs(z5) * abs(z6) * abs(z7) * abs(z8) * abs(z9) * abs(z10));
        double x = projectX(frequency) * mWidth;
        double y = projectY(decibel) * mHeight;

        if (i == 0) frequencyResponse.moveTo(x, y);
        else frequencyResponse.lineTo(x, y);
    }

    // Draw grid lines
    if(mGridVisible){
        QColor gridColor = palette().color(QPalette::WindowText);
        gridColor.setAlpha(30);
        painter.setPen(QPen(gridColor, 1.0, Qt::DashLine));

        float decibel = MIN_DB + 3.0f;
        while (decibel <= MAX_DB - 3) {
            float y = projectY(decibel) * mHeight;
            if (abs(decibel) < 0.1f) {
                // Emphasize 0 dB line
                QColor zeroLineColor = palette().color(QPalette::WindowText);
                zeroLineColor.setAlpha(60);
                painter.setPen(QPen(zeroLineColor, 1.2, Qt::SolidLine));
                painter.drawLine(0.0f, y, (float)mWidth, y);
                painter.setPen(QPen(gridColor, 1.0, Qt::DashLine));
            } else {
                painter.drawLine(0.0f, y, (float)mWidth, y);
            }
            decibel += 3;
        }
    }

    // Draw translucent gradient fill under the curve
    QPainterPath frequencyResponseBackground;
    frequencyResponseBackground.addPath(frequencyResponse);
    frequencyResponseBackground.lineTo(mWidth, mHeight);
    frequencyResponseBackground.lineTo(0.0f, mHeight);

    QLinearGradient gradient(QPointF(0, 0), QPointF(0, mHeight));
    QColor topGrad = mAccentColor;
    topGrad.setAlpha(85);
    QColor botGrad = mAccentColor;
    botGrad.setAlpha(8);
    gradient.setColorAt(0.0, topGrad);
    gradient.setColorAt(1.0, botGrad);

    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawPath(frequencyResponseBackground);

    // Draw the curve line
    painter.setPen(QPen(QBrush(mAccentColor), 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(frequencyResponse);

    // Draw band labels and knobs
    QColor textColor = palette().color(QPalette::WindowText);
    QFont font = painter.font();
    font.setPointSize(9);
    font.setWeight(QFont::DemiBold);
    painter.setFont(font);

    for (int i = 0; i < BANDS_NUM; i++) {
        double frequency = 15.625 * pow(2.0, i + 1.0);
        double x = projectX(frequency) * mWidth;
        double y = projectY(mLevels[i]) * mHeight;

        QString frequencyText;
        if (frequency < 1000)
            frequencyText = QString::asprintf("%.0f", frequency);
        else
            frequencyText = QString::asprintf("%.0fk", frequency / 1000.0);

        QString gainText = QString::asprintf("%+.1f", mLevels[i]);

        // Draw knob handles with modern halo
        if ((mManual && i == mSelectedBand && mHoldDown) || mAlwaysDrawHandles) {
            bool isSelected = (mManual && i == mSelectedBand && mHoldDown);
            float r = isSelected ? 8.5f : 6.5f;

            if (isSelected) {
                // Outer glow halo
                QColor haloColor = mAccentColor;
                haloColor.setAlpha(60);
                painter.setPen(Qt::NoPen);
                painter.setBrush(haloColor);
                painter.drawEllipse(QPointF(x, y), r + 4.0f, r + 4.0f);
            }

            painter.setPen(QPen(palette().color(QPalette::Window), 2.0));
            painter.setBrush(mAccentColor);
            painter.drawEllipse(QPointF(x, y), r, r);
        }

        // Draw gain and frequency labels
        painter.setPen(textColor);
        QRectF gainRect(x - 30, 4, 60, 16);
        painter.drawText(gainRect, Qt::AlignCenter, gainText);

        QRectF freqRect(x - 30, mHeight - 20, 60, 16);
        QColor subTextColor = textColor;
        subTextColor.setAlpha(160);
        painter.setPen(subTextColor);
        painter.drawText(freqRect, Qt::AlignCenter, frequencyText);
    }
}

void LiquidEqualizerWidget::setBand(int i, float value, bool animate, bool manual) {
    mSelectedBand = i;
    mManual = manual;
    mRealLevels[i] = value;

    if(animate){
        if(anim[i] != nullptr)
            anim[i]->stop();
        anim[i] = new QVariantAnimation(this);
        anim[i]->setDuration(500);
        anim[i]->setEasingCurve(QEasingCurve(QEasingCurve::Type::InOutCirc));
        anim[i]->setStartValue(mLevels[i]);
        anim[i]->setEndValue(value);
        anim[i]->setDirection(QVariantAnimation::Direction::Forward);

        connect(anim[i],QOverload<const QVariant &>::of(&QVariantAnimation::valueChanged),[this,i](const QVariant& v){
            mLevels[i] = v.toFloat();
            repaint();
        });

        anim[i]->start();

    }
    else{
        mLevels[i] = value;
        repaint();
    }
}

float LiquidEqualizerWidget::getBand(int i){
    return mRealLevels[i];
}

void LiquidEqualizerWidget::setBands(const QVector<float>& vector, bool animate){
    int availableBandCount = (vector.count() < BANDS_NUM) ? vector.count() - 1 : BANDS_NUM;;
    for(int i = 0; i < availableBandCount; i++){
        setBand(i,vector.at(i),animate);
    }
    repaint();
}

QVector<float> LiquidEqualizerWidget::getBands(){
    QVector<float> vector;
    for(float mLevel : mRealLevels)
        vector.push_back(mLevel);
    return vector;
}
