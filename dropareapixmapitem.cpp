#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>
#include <QCursor>
#include <QDebug>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFrame>
#include <QObject>

#include "dropareapixmapitem.h"
#include "archer_tower_lv1.h"
#include "artillery_tower_lv1.h"
#include "barracks_tower_lv1.h"
#include "mage_tower_lv1.h"
DropAreaPixmapItem::DropAreaPixmapItem(const QPixmap &normalPix, const QPixmap &hoverPix, QGraphicsScene* scene, QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent), m_normalPix(normalPix), m_hoverPix(hoverPix), m_scene(scene)
{
    setPixmap(m_normalPix);          // 默认显示正常图片
    setAcceptHoverEvents(true);      // 启用悬停事件
    towerType=0;
    towerLevel=0;
    // 让点击区域基于图片的不透明部分
    setShapeMode(QGraphicsPixmapItem::HeuristicMaskShape);
}

void DropAreaPixmapItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    setPixmap(m_hoverPix);   // 切换到悬停图片
    QGraphicsPixmapItem::hoverEnterEvent(event);
}
bool DropAreaPixmapItem::eventFilter(QObject *watched, QEvent *event)
{
    QPushButton *btn = qobject_cast<QPushButton*>(watched);
    if (btn && m_currentMenuFrame && btn->parent() == m_currentMenuFrame) {
        if (event->type() == QEvent::Enter) {
            QString hoverBg = btn->property("hoverBg").toString();
            if (!hoverBg.isEmpty() && m_bgLabel) {
                m_bgLabel->setPixmap(QPixmap(hoverBg));
            }
        }
    }

    if (event->type() == QEvent::GraphicsSceneMousePress) {
        QGraphicsSceneMouseEvent *mouseEvent = static_cast<QGraphicsSceneMouseEvent*>(event);
        // 获取点击位置下的图形项
        QGraphicsItem *clickedItem = scene()->itemAt(mouseEvent->scenePos(), QTransform());

        // 检查点击的是否是当前打开的菜单 proxy
        bool isClickOnMenu = (clickedItem == m_customMenuProxy);
        // 如果菜单内部有按钮等子项，点击子项时 clickedItem 可能是子项，需要向上查找
        if (!isClickOnMenu && m_customMenuProxy && clickedItem) {
            // 检查 clickedItem 是否是 menuProxy 的子项（例如 QGraphicsProxyWidget 内的按钮）
            QGraphicsItem *parent = clickedItem->parentItem();
            while (parent) {
                if (parent == m_customMenuProxy) {
                    isClickOnMenu = true;
                    break;
                }
                parent = parent->parentItem();
            }
        }

        if (!isClickOnMenu) {
            // 点击外部，关闭菜单
            closeCustomMenu();
        }
    }
    return QObject::eventFilter(watched, event);
}

void DropAreaPixmapItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    setPixmap(m_normalPix);  // 恢复正常图片
    QGraphicsPixmapItem::hoverLeaveEvent(event);
}

void DropAreaPixmapItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    int totalWidth = 200;
    int totalHeight = 200;
    int btnWidth = 52;
    int btnHeight = 52;
    int spacing = 10;
    int marginX[7] = {123,123,25,25,74,74,123};
    int marginY[7] = {25,123,123,25,11,136,123};
    if (event->button() == Qt::LeftButton) {
        // 如果已经有自定义菜单打开，先关闭它
        closeCustomMenu();

        // 创建自定义菜单的内容
        QFrame *menuFrame = new QFrame;
        menuFrame->setWindowFlags(Qt::FramelessWindowHint);
        // menuFrame->setAttribute(Qt::WA_TranslucentBackground);
        menuFrame->setStyleSheet(
            "QFrame {"
                " border-image: url(:/images/circle.png);"
                // "background-color: rgba(255,0,0,0.5);"
                "background: transparent;"
                " border: 0px solid white;"
            " }"
            "QPushButton {"
                " background-color: transparent;"
                " border: none;"
                " padding: 0px;"
                " margin: 0px;"
            " }"

            "QPushButton:hover {"
                " background-color: transparent;"
                " border: none;"
                " padding: 0px;"
                " margin: 0px;"
            " }"
            );

        menuFrame->setLayout(nullptr);
        menuFrame->setFixedSize(totalWidth, totalHeight);

        // 创建图片按钮
        if (towerType==0){

            QLabel *bgLabel = new QLabel(menuFrame);
            bgLabel->setGeometry(menuFrame->rect());   // 大小与菜单面板一致
            bgLabel->setPixmap(QPixmap(":/images/oldk.png"));  // 默认背景图片
            bgLabel->lower();

            QPushButton *newMage = new QPushButton(menuFrame);
            newMage->setIcon(QIcon(":/images/"
                                "mage1"
                                ".png"));
            newMage->setIconSize(QSize(btnWidth, btnHeight));
            newMage->setFixedSize(btnWidth, btnHeight);
            newMage->setFlat(true);
            newMage->move(marginX[0], marginY[0]);     // 第一个按钮的坐标

            QPushButton *newArtillery = new QPushButton(menuFrame);
            newArtillery->setIcon(QIcon(":/images/"
                                "artillery1"
                                ".png"));
            newArtillery->setIconSize(QSize(btnWidth, btnHeight));
            newArtillery->setFixedSize(btnWidth, btnHeight);
            newArtillery->setFlat(true);
            newArtillery->move(marginX[1], marginY[1]);

            QPushButton *newBarracks = new QPushButton(menuFrame);
            newBarracks->setIcon(QIcon(":/images/"
                                "barracks1"
                                ".png"));
            newBarracks->setIconSize(QSize(btnWidth, btnHeight));
            newBarracks->setFixedSize(btnWidth, btnHeight);
            newBarracks->setFlat(true);
            newBarracks->move(marginX[2], marginY[2]);

            QPushButton *newArcher = new QPushButton(menuFrame);
            newArcher->setIcon(QIcon(":/images/"
                                "archer1"
                                ".png"));
            newArcher->setIconSize(QSize(btnWidth, btnHeight));
            newArcher->setFixedSize(btnWidth, btnHeight);
            newArcher->setFlat(true);
            newArcher->move(marginX[3], marginY[3]);

            // 连接按钮点击信号
            QObject::connect(newMage, &QPushButton::clicked, this, [this](){
                qDebug() << "选择了mage";
                closeCustomMenu();
                // 在这里实现放置逻辑
                tower = new MageTowerLv1();
                tower->setPos(this->pos()+QPoint(9,10));
                towerLevel=1;
                towerType=1;
                m_scene->addItem(tower);
            });
            QObject::connect(newArtillery, &QPushButton::clicked, this, [this](){
                qDebug() << "选择了artillery";
                closeCustomMenu();
                // 在这里实现放置逻辑
                tower = new ArtilleryTowerLv1();
                tower->setPos(this->pos()+QPoint(13,16));
                towerLevel=1;
                towerType=2;
                m_scene->addItem(tower);
            });
            QObject::connect(newBarracks, &QPushButton::clicked, this, [this](){
                qDebug() << "选择了barracks";
                closeCustomMenu();
                // 在这里实现放置逻辑
                tower = new BarracksTowerLv1();
                tower->setPos(this->pos()+QPoint(78,70));
                towerLevel=1;
                towerType=3;
                m_scene->addItem(tower);
            });
            QObject::connect(newArcher, &QPushButton::clicked, this, [this](){
                qDebug() << "选择了archer";
                closeCustomMenu();
                // 在这里实现放置逻辑
                tower = new ArcherTowerLv1();
                tower->setPos(this->pos()+QPoint(8,10));
                towerLevel=1;
                towerType=4;
                m_scene->addItem(tower);
            });

            newMage->installEventFilter(this);
            newMage->setProperty("hoverBg", ":/images/mage0.png");
            newBarracks->installEventFilter(this);
            newBarracks->setProperty("hoverBg", ":/images/barracks0.png");
            newArcher->installEventFilter(this);
            newArcher->setProperty("hoverBg", ":/images/archer0.png");
            newArtillery->installEventFilter(this);
            newArtillery->setProperty("hoverBg", ":/images/artillery0.png");
            m_currentMenuFrame = menuFrame;
            m_bgLabel = bgLabel;
        }
        else {
            QPushButton *upgrade = new QPushButton(menuFrame);
            upgrade->setIcon(QIcon(":/images/"
                                   "upgrade1"
                                   ".png"));
            upgrade->setIconSize(QSize(btnWidth, btnHeight));
            upgrade->setFixedSize(btnWidth, btnHeight);
            upgrade->setFlat(true);
            upgrade->move(marginX[4], marginY[4]);     // 第一个按钮的坐标

            QPushButton *destroy = new QPushButton(menuFrame);
            destroy->setIcon(QIcon(":/images/"
                                   "commit1"
                                   ".png"));
            destroy->setIconSize(QSize(btnWidth, btnHeight));
            destroy->setFixedSize(btnWidth, btnHeight);
            destroy->setFlat(true);
            destroy->move(marginX[5], marginY[5]);

            QObject::connect(upgrade, &QPushButton::clicked, this, [this](){
                qDebug() << "选择了upgrade";
                closeCustomMenu();
                // 在这里实现放置逻辑

            });
            QObject::connect(destroy, &QPushButton::clicked, this, [this](){
                qDebug() << "选择了destory";
                closeCustomMenu();
                // 在这里实现放置逻辑
                towerType=0;
                towerLevel=0;
                delete tower;
            });
            if (towerType==3){
                QPushButton *reset = new QPushButton(menuFrame);
                reset->setIcon(QIcon(":/images/"
                                       "oldk"
                                       ".png"));
                reset->setIconSize(QSize(btnWidth, btnHeight));
                reset->setFixedSize(btnWidth, btnHeight);
                reset->setFlat(true);
                reset->move(marginX[6], marginY[6]);
                QObject::connect(reset, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了reset";
                    closeCustomMenu();
                    // 在这里实现放置逻辑
                });
            }
        }
        // 将QFrame嵌入到场景中
        m_customMenuProxy = scene()->addWidget(menuFrame);
        m_customMenuProxy->setZValue(1000); // 确保菜单在最上层
        m_customMenuProxy->setPos(this->pos()-QPoint(48,70));

        // 实现点击外部关闭菜单
        scene()->installEventFilter(this);
        event->accept();
    } else {
        QGraphicsPixmapItem::mousePressEvent(event);
    }
}
void DropAreaPixmapItem::closeCustomMenu()
{
    if (m_customMenuProxy) {
        if (scene())
            scene()->removeEventFilter(this);
        m_customMenuProxy->deleteLater();
        m_customMenuProxy = nullptr;
    }
}