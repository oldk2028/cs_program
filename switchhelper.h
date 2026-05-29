#ifndef SWITCHHELPER_H
#define SWITCHHELPER_H

#include <QObject>
#include <QStackedLayout>

class SwitchHelper : public QObject
{
    Q_OBJECT

public:
    QStackedLayout *layout;

public slots:
    void startGame()
    {
        layout->setCurrentIndex(1);
    }
};

#endif