#include "overlaymsgproxy.h"
#include "dialog/qmessageoverlay.h"

#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QLabel>
#include <QFile>
#include <QTextStream>
#include <QGridLayout>
#include <QPushButton>

OverlayMsgProxy::OverlayMsgProxy(QWidget* _obj)
{
    lightBox = new QMessageOverlay(_obj,false);
    obj = _obj;
}

void OverlayMsgProxy::openError(QString title, QString desc, QString close){
    openBase(title,desc,":/icons/error.svg",close,"#d72828");
}
void OverlayMsgProxy::openNormal(QString title, QString desc, QString color){
    openBase(title,desc,"",tr("Close"),color);
}
void OverlayMsgProxy::openBase(QString title, QString desc, QString icon, QString close, QString color){
    if (lightBox->layout()) {
        QLayoutItem* item;
        while ((item = lightBox->layout()->takeAt(0)) != nullptr) {
            if (item->widget()) delete item->widget();
            delete item;
        }
        delete lightBox->layout();
    }

    QLabel* lbTitle = new QLabel(title);
    lbTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: white;");
    QLabel* lbIcon = new QLabel;
    if (!icon.isEmpty()) lbIcon->setPixmap(QPixmap(icon));
    QLabel* lbDescription = new QLabel(desc);
    lbDescription->setStyleSheet("font-size: 13px; color: #e0e0e0;");
    lbDescription->setWordWrap(true);
    QPushButton* lbClose = new QPushButton(close);

    QGridLayout* lbLayout = new QGridLayout;
    lbLayout->setRowStretch(0, 1);
    lbLayout->setColumnStretch(0, 1);
    lbLayout->addWidget(lbTitle, 1, 1);
    lbLayout->addWidget(lbIcon, 1, 2, Qt::AlignRight);
    lbLayout->setColumnStretch(3, 1);
    lbLayout->addWidget(lbDescription, 2, 1, 1, 2);
    lbLayout->addWidget(lbClose, 3, 2);
    lbLayout->setRowStretch(4, 1);

    QString btnStyle = "QPushButton { background-color: " + color + "; color: white; border-radius: 4px; padding: 8px 20px; font-weight: bold; font-size: 13px; } QPushButton:hover { opacity: 0.9; }";
    QFile f(":/overlay.qss");
    if(f.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream ts(&f);
        QString s = ts.readAll();
        if(!s.isEmpty())
            btnStyle = s.replace("#e67e22", color);
    }
    lbClose->setStyleSheet(btnStyle);

    QGraphicsOpacityEffect *eff = new QGraphicsOpacityEffect();
    lightBox->setGraphicsEffect(eff);
    lightBox->show();

    QPropertyAnimation *a = new QPropertyAnimation(eff,"opacity");
    a->setDuration(500);
    a->setStartValue(0);
    a->setEndValue(1);
    a->setEasingCurve(QEasingCurve::InBack);
    a->start(QPropertyAnimation::DeleteWhenStopped);

    connect(lbClose, &QPushButton::clicked, this, &OverlayMsgProxy::buttonPressed);
    connect(lbClose, &QPushButton::clicked, lightBox, [lbClose,this](){
        lbClose->setEnabled(false);
        QGraphicsOpacityEffect *eff2 = new QGraphicsOpacityEffect();
        lightBox->setGraphicsEffect(eff2);
        QPropertyAnimation *a = new QPropertyAnimation(eff2,"opacity");
        a->setDuration(500);
        a->setStartValue(1);
        a->setEndValue(0);
        a->setEasingCurve(QEasingCurve::OutBack);
        a->start(QPropertyAnimation::DeleteWhenStopped);
        connect(a,&QAbstractAnimation::finished, [this](){
            lightBox->hide();
        });
    });
    lightBox->setLayout(lbLayout);
}

void OverlayMsgProxy::hide(){
    lightBox->hide();
}
