#include "artillery_tower_lv1.h"
#include "base_enemy.h"
#include "bomb.h"
#include "sound_manager.h"

#include <QGraphicsScene>
#include <QPainter>
#include <QDebug>
#include <QFile>
#include <QHash>
#include <QRegularExpression>
#include <QTransform>

namespace {

struct AtlasFrame
{
    QRect textureRect;
    QPoint drawPos;
    bool rotated = false;
};

static bool parseRectText(const QString &text, QRect *rect)
{
    QRegularExpression re(R"(\{\{(-?\d+),\s*(-?\d+)\},\s*\{(-?\d+),\s*(-?\d+)\}\})");
    QRegularExpressionMatch match = re.match(text);

    if (!match.hasMatch()) {
        return false;
    }

    int x = match.captured(1).toInt();
    int y = match.captured(2).toInt();
    int w = match.captured(3).toInt();
    int h = match.captured(4).toInt();

    *rect = QRect(x, y, w, h);
    return true;
}

static QHash<QString, AtlasFrame> loadArtilleryFrameMap()
{
    QHash<QString, AtlasFrame> result;

    QFile file(":/assets/towers-hd.plist");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open towers-hd.plist";
        return result;
    }

    QString text = QString::fromUtf8(file.readAll());

    QRegularExpression frameRe(
        R"(<key>(tower_artillery_lvl1_[^<]+\.png)</key>\s*<dict>(.*?)</dict>)",
        QRegularExpression::DotMatchesEverythingOption
        );

    QRegularExpression textureRectRe(
        R"(<key>textureRect</key>\s*<string>(.*?)</string>)",
        QRegularExpression::DotMatchesEverythingOption
        );

    QRegularExpression spriteColorRectRe(
        R"(<key>spriteColorRect</key>\s*<string>(.*?)</string>)",
        QRegularExpression::DotMatchesEverythingOption
        );

    QRegularExpression rotatedRe(
        R"(<key>textureRotated</key>\s*<(true|false)/>)",
        QRegularExpression::DotMatchesEverythingOption
        );

    QRegularExpression aliasesBlockRe(
        R"(<key>aliases</key>\s*<array>(.*?)</array>)",
        QRegularExpression::DotMatchesEverythingOption
        );

    QRegularExpression aliasRe(
        R"(<string>([^<]+)</string>)"
        );

    QRegularExpressionMatchIterator it = frameRe.globalMatch(text);

    while (it.hasNext()) {
        QRegularExpressionMatch frameMatch = it.next();

        QString frameName = frameMatch.captured(1);
        QString dictText = frameMatch.captured(2);

        QRect textureRect;
        QRect spriteColorRect;

        QRegularExpressionMatch textureMatch = textureRectRe.match(dictText);
        QRegularExpressionMatch colorMatch = spriteColorRectRe.match(dictText);

        if (!textureMatch.hasMatch() || !colorMatch.hasMatch()) {
            continue;
        }

        if (!parseRectText(textureMatch.captured(1), &textureRect)) {
            continue;
        }

        if (!parseRectText(colorMatch.captured(1), &spriteColorRect)) {
            continue;
        }

        QRegularExpressionMatch rotatedMatch = rotatedRe.match(dictText);

        AtlasFrame frame;
        frame.textureRect = textureRect;
        frame.drawPos = spriteColorRect.topLeft();
        frame.rotated = rotatedMatch.hasMatch() && rotatedMatch.captured(1) == "true";

        result.insert(frameName, frame);

        QRegularExpressionMatch aliasesBlockMatch = aliasesBlockRe.match(dictText);
        if (aliasesBlockMatch.hasMatch()) {
            QString aliasesText = aliasesBlockMatch.captured(1);
            QRegularExpressionMatchIterator aliasIt = aliasRe.globalMatch(aliasesText);

            while (aliasIt.hasNext()) {
                QString aliasName = aliasIt.next().captured(1);

                if (aliasName.startsWith("tower_artillery_lvl1_")) {
                    result.insert(aliasName, frame);
                }
            }
        }
    }

    return result;
}

static QPixmap loadArtilleryLayer(const QString &frameName, QPoint *drawPos)
{
    static QHash<QString, AtlasFrame> frameMap = loadArtilleryFrameMap();
    static QPixmap spriteSheet(":/assets/towers-hd.png");

    if (spriteSheet.isNull()) {
        qWarning() << "Failed to load towers-hd.png";
        return QPixmap();
    }

    if (!frameMap.contains(frameName)) {
        return QPixmap();
    }

    AtlasFrame frame = frameMap.value(frameName);

    QPixmap layer = spriteSheet.copy(frame.textureRect);

    if (frame.rotated) {
        layer = layer.transformed(QTransform().rotate(-90), Qt::SmoothTransformation);
    }

    if (drawPos) {
        *drawPos = frame.drawPos;
    }

    return layer;
}

}

ArtilleryTowerLv1::ArtilleryTowerLv1(QGraphicsItem *parent)
    : BaseTower(parent),
    m_animationTimer(new QTimer(this)),
    m_animationFrame(1),
    m_isAttackAnimating(false)
{
    //一级炮塔参数：伤害20，范围160，建造120，升级150，攻击间隔3000ms
    setTowerStats(
        ARTILLERY_1,
        1,
        20,
        160.0,
        120,
        150,
        180.0,
        3000
        );

    QPixmap pixmap = artilleryPixmap(1);

    if (pixmap.isNull()) {
        qDebug() << "ArtilleryTowerLv1 pixmap is null";
    } else {
        setPixmap(pixmap);
        setTransformOriginPoint(boundingRect().center());
    }

    // 攻击动画计时器：只在 startAttackAnimation() 中启动
    connect(m_animationTimer, &QTimer::timeout,
            this, &ArtilleryTowerLv1::updateAttackAnimation,
            Qt::UniqueConnection);
    startBuildAnimation();
}
//炮塔销毁前停止动画计时器
ArtilleryTowerLv1::~ArtilleryTowerLv1()
{
    if (m_animationTimer) {
        m_animationTimer->stop();
        QObject::disconnect(m_animationTimer, nullptr, this, nullptr);
    }
}

//炮塔建造完成后的处理
void ArtilleryTowerLv1::onBuildFinished()
{
    SoundManager::playArtilleryReady();

    m_animationFrame = 1;
    m_isAttackAnimating = false;

    setPixmap(artilleryPixmap(1));
    setTransformOriginPoint(boundingRect().center());
}

void ArtilleryTowerLv1::updateTower()
{
    if (level() >= 3) {
        return;
    }

    const int nextLevel = level() + 1;
    setTowerStats(nextLevel == 2 ? ARTILLERY_2 : ARTILLERY_3,
                  nextLevel,
                  nextLevel == 2 ? 34 : 52,
                  nextLevel == 2 ? 180.0 : 205.0,
                  buildMoney(),
                  nextLevel == 2 ? 240 : 0,
                  nextLevel == 2 ? 205.0 : 205.0,
                  nextLevel == 2 ? 2600 : 2200);

    QPixmap towerPixmap = artilleryPixmap(1);
    if (!towerPixmap.isNull()) {
        setPixmap(towerPixmap);
        setTransformOriginPoint(boundingRect().center());
        alignToBasePosition();
    }

    startBuildAnimation();
}


QPixmap ArtilleryTowerLv1::artilleryPixmap(int frameIndex) const
{
    QPixmap result(120, 112);
    result.fill(Qt::transparent);

    QPainter painter(&result);

    for (int layer = 1; layer <= 7; ++layer) {
        int layerFrameIndex = frameIndex;

        //layer6稍晚一点
        if (layer == 6) {
            layerFrameIndex = frameIndex + 28;

            if (layerFrameIndex > 35) {
                layerFrameIndex -= 35;
            }
        }

        QString frameName = QString("tower_artillery_lvl1_layer%1_%2.png")
                                .arg(layer)
                                .arg(layerFrameIndex, 4, 10, QChar('0'));

        QPoint drawPos;
        QPixmap layerPixmap = loadArtilleryLayer(frameName, &drawPos);

        if (!layerPixmap.isNull()) {
            painter.drawPixmap(drawPos, layerPixmap);
        }
    }

    painter.end();
    return result;
}

//播放一次炮塔攻击动画
void ArtilleryTowerLv1::startAttackAnimation()
{
    // 如果上一轮攻击动画还没播完，就不要重复启动
    if (m_isAttackAnimating) {
        return;
    }

    m_isAttackAnimating = true;
    m_animationFrame = 1;

    // 立刻显示第一帧，避免等到下一次 timeout 才有反应
    setPixmap(artilleryPixmap(m_animationFrame));
    setTransformOriginPoint(boundingRect().center());

    ++m_animationFrame;

    if (m_animationTimer && !m_animationTimer->isActive()) {
        m_animationTimer->start(33);
    }
}

//逐帧更新炮塔攻击动画
void ArtilleryTowerLv1::updateAttackAnimation()
{
    if (!m_isAttackAnimating) {
        if (m_animationTimer) {
            m_animationTimer->stop();
        }
        return;
    }

    //攻击动画播放完毕
    if (m_animationFrame > 35) {
        if (m_animationTimer) {
            m_animationTimer->stop();
        }

        m_animationFrame = 1;
        m_isAttackAnimating = false;

        //回到静止待机帧
        setPixmap(artilleryPixmap(1));
        setTransformOriginPoint(boundingRect().center());
        return;
    }

    //显示当前攻击动画帧
    setPixmap(artilleryPixmap(m_animationFrame));
    setTransformOriginPoint(boundingRect().center());

    ++m_animationFrame;
}


void ArtilleryTowerLv1::attackEnemy(BaseEnemy *enemy)
{
    if (!enemy || enemy->isDead() || !scene()) {
        return;
    }
    //开始播放一次炮塔攻击动画
    startAttackAnimation();
    Bomb *bomb = new Bomb();

    bomb->setDamage(force());
    bomb->setExplosionRadius(50.0);

    //炮塔打敌人当前位置，不追踪敌人；
    bomb->setTargetPoint(enemy->centerPos());

    QPointF shootPos = sceneBoundingRect().center();
    shootPos.setY(shootPos.y() - 25);

    bomb->setPos(shootPos);

    scene()->addItem(bomb);
    bomb->startMove();
}
