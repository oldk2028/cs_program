#include "LevelData.h"

#include <QObject>
//负责管理金币、关卡、生命
class LevelManager:public QObject{
    Q_OBJECT

private:
    LevelData m_currentLevel;
    int m_gold=0;
    int m_live=0;

public:
    explicit LevelManager(QObject *parent=nullptr);

    void setLevel(const LevelData &level); 
    const LevelData &currentLevel() const;

    //返回相应数值
    int gold() const;
    int lives() const;
    int totalWaves() const;

    bool spendGold(int amount); //钱不够返回false
    void addGold(int amount);
    void loseLife(int amount=1);
    void returnInitialState(); //回到初始状态
};
