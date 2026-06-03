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
#include "pointselector.h"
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
    QPointF center = this->pos() + QPointF(50,40);
    if (btn && m_currentMenuFrame && btn->parent() == m_currentMenuFrame) {
        QString hoverBg = btn->property("hoverBg").toString();
        if (event->type() == QEvent::Enter) {
            if (!hoverBg.isEmpty() && m_bgLabel) {
                if (hoverBg==":/images/mage_tower.png"){
                    m_bgLabel->move(QPoint(60,-18));
                    m_range->setScale(160.0 / 200);
                }
                else if (hoverBg==":/images/artillery_tower.png"){
                    m_bgLabel->move(QPoint(46,-18));
                    m_range->setScale(160.0 / 200);
                }
                else if (hoverBg==":/images/archer_tower.png"){
                    m_bgLabel->move(QPoint(60,-16));
                    m_range->setScale(160.0 / 200);
                }
                else if (hoverBg==":/images/barracks_tower.png"){
                    m_bgLabel->move(QPoint(60,-20));
                    m_range->setScale(130.0 / 200);
                }
                else {
                    m_range->setScale(tower->nextScope()/ 200.0);
                    centerPixmapItemAt(m_range, center);
                    return QObject::eventFilter(watched, event);
                }
                m_bgLabel->setPixmap(QPixmap(hoverBg));
                centerPixmapItemAt(m_range, center);
            }
        }
        else if (event->type() == QEvent::Leave) {
            // 鼠标离开按钮，隐藏预览图片
            if (m_bgLabel) {
                m_bgLabel->clear();
            }
            if (m_range && hoverBg == "shuai") {
                m_range->setScale(tower->scope()/200.0);
                centerPixmapItemAt(m_range, center);
            }
            if (m_range && hoverBg != "shuai") {
                m_range->setScale(0);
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
            if (m_range){
                m_range->setScale(0);
            }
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
    int totalWidth = 210;
    int totalHeight = 210;
    int btnWidth = 52;
    int btnHeight = 52;
    int spacing = 10;
    int marginX[7] = {128,128,20,20,71,71,133};
    int marginY[7] = {20,128,128,20,-2,152,133};
    if (event->button() == Qt::LeftButton) {
        // 如果已经有自定义菜单打开，先关闭它
        closeCustomMenu();

        // 创建自定义菜单的内容
        QFrame *menuFrame = new QFrame;
        menuFrame->setWindowFlags(Qt::FramelessWindowHint);
        // menuFrame->setAttribute(Qt::WA_TranslucentBackground);
        menuFrame->setStyleSheet(
            "QFrame {"
                // " border-image: url(:/images/circle.png);"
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

        // 显示攻击范围
        m_range = new QGraphicsPixmapItem();
        QPixmap rangeCircle(":/images/range.png");
        m_range->setPixmap(rangeCircle);
        m_range->setScale(0);
        m_scene->addItem(m_range);

        QLabel *bgLabel = new QLabel(menuFrame);
        bgLabel->setGeometry(menuFrame->rect());   // 大小与菜单面板一致
        bgLabel->setPixmap(QPixmap());
        bgLabel->lower();

        // 创建图片按钮
        if (towerType==0){
            QLabel *bg = new QLabel(menuFrame);
            bg->setGeometry(menuFrame->rect());   // 大小与菜单面板一致
            bg->setPixmap(QPixmap(":/images/circle.png"));  // 默认背景图片
            bg->move(QPoint(-20,-7));
            bg->lower();

            QPushButton *newMage = new QPushButton(menuFrame);
            if (true){
                newMage->setIcon(QIcon(":/images/"
                                       "mage1"
                                       ".png"));
            }
            else {
                newMage->setIcon(QIcon(":/images/"
                                       "mage0"
                                       ".png"));
            }
            newMage->setIconSize(QSize(btnWidth, btnHeight));
            newMage->setFixedSize(btnWidth, btnHeight);
            newMage->setFlat(true);
            newMage->move(marginX[0], marginY[0]);

            QLabel *mageLabel = new QLabel(menuFrame);
            mageLabel->setPixmap(QPixmap(":/images/box.png"));
            mageLabel->setAlignment(Qt::AlignCenter);
            mageLabel->setFixedSize(30, 15);
            mageLabel->move(QPoint(marginX[0]+10,marginY[0]+46));
            QLabel *magePrice = new QLabel(menuFrame);
            magePrice->setText("100");
            magePrice->setStyleSheet("color:#FFD700; font: bold 10px; background: transparent;");
            magePrice->setAlignment(Qt::AlignCenter);
            magePrice->setFixedSize(30, 15);
            magePrice->move(QPoint(marginX[0]+10,marginY[0]+46));
            magePrice->raise();

            QPushButton *newArtillery = new QPushButton(menuFrame);
            if (false){
                newArtillery->setIcon(QIcon(":/images/"
                                            "artillery1"
                                            ".png"));
            }
            else {
                newArtillery->setIcon(QIcon(":/images/"
                                            "artillery0"
                                            ".png"));
            }
            newArtillery->setIconSize(QSize(btnWidth, btnHeight));
            newArtillery->setFixedSize(btnWidth, btnHeight);
            newArtillery->setFlat(true);
            newArtillery->move(marginX[1], marginY[1]);

            QLabel *artilleryLabel = new QLabel(menuFrame);
            artilleryLabel->setPixmap(QPixmap(":/images/box.png"));
            artilleryLabel->setAlignment(Qt::AlignCenter);
            artilleryLabel->setFixedSize(30, 15);
            artilleryLabel->move(QPoint(marginX[1]+10,marginY[1]+46));
            QLabel *artilleryPrice = new QLabel(menuFrame);
            artilleryPrice->setText("120");
            artilleryPrice->setStyleSheet("color:#FFD700; font: bold 10px; background: transparent;");
            artilleryPrice->setAlignment(Qt::AlignCenter);
            artilleryPrice->setFixedSize(30, 15);
            artilleryPrice->move(QPoint(marginX[1]+10,marginY[1]+46));
            artilleryPrice->raise();

            QPushButton *newBarracks = new QPushButton(menuFrame);
            if (true) {
                newBarracks->setIcon(QIcon(":/images/"
                                           "barracks1"
                                           ".png"));
            }
            else {
                newBarracks->setIcon(QIcon(":/images/"
                                           "barracks0"
                                           ".png"));
            }
            newBarracks->setIconSize(QSize(btnWidth, btnHeight));
            newBarracks->setFixedSize(btnWidth, btnHeight);
            newBarracks->setFlat(true);
            newBarracks->move(marginX[2], marginY[2]);

            QLabel *barracksLabel = new QLabel(menuFrame);
            barracksLabel->setPixmap(QPixmap(":/images/box.png"));
            barracksLabel->setAlignment(Qt::AlignCenter);
            barracksLabel->setFixedSize(30, 15);
            barracksLabel->move(QPoint(marginX[2]+10,marginY[2]+46));
            QLabel *barracksPrice = new QLabel(menuFrame);
            barracksPrice->setText("70");
            barracksPrice->setStyleSheet("color:#FFD700; font: bold 10px; background: transparent;");
            barracksPrice->setAlignment(Qt::AlignCenter);
            barracksPrice->setFixedSize(30, 15);
            barracksPrice->move(QPoint(marginX[2]+10,marginY[2]+46));
            barracksPrice->raise();

            QPushButton *newArcher = new QPushButton(menuFrame);
            if (false) {
                newArcher->setIcon(QIcon(":/images/"
                                         "archer1"
                                         ".png"));
            }
            else {
                newArcher->setIcon(QIcon(":/images/"
                                         "archer0"
                                         ".png"));
            }
            newArcher->setIconSize(QSize(btnWidth, btnHeight));
            newArcher->setFixedSize(btnWidth, btnHeight);
            newArcher->setFlat(true);
            newArcher->move(marginX[3], marginY[3]);

            QLabel *archerLabel = new QLabel(menuFrame);
            archerLabel->setPixmap(QPixmap(":/images/box.png"));
            archerLabel->setAlignment(Qt::AlignCenter);
            archerLabel->setFixedSize(30, 15);
            archerLabel->move(QPoint(marginX[3]+10,marginY[3]+46));
            QLabel *archerPrice = new QLabel(menuFrame);
            archerPrice->setText("70");
            archerPrice->setStyleSheet("color:#FFD700; font: bold 10px; background: transparent;");
            archerPrice->setAlignment(Qt::AlignCenter);
            archerPrice->setFixedSize(30, 15);
            archerPrice->move(QPoint(marginX[3]+10,marginY[3]+46));
            archerPrice->raise();

            // 连接按钮点击信号
            if (true) {
                QObject::connect(newMage, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了mage";
                    closeCustomMenu();
                    tower = new MageTowerLv1();
                    tower->setPos(this->pos()+QPoint(9,10));
                    towerLevel=1;
                    towerType=1;
                    m_scene->addItem(tower);
                });
            }
            else {
                QObject::connect(newMage, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了mage";
                    closeCustomMenu();
                });
            }
            if (false) {
                QObject::connect(newArtillery, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了artillery";
                    closeCustomMenu();
                    tower = new ArtilleryTowerLv1();
                    tower->setPos(this->pos()+QPoint(13,16));
                    towerLevel=1;
                    towerType=2;
                    m_scene->addItem(tower);
                });
            }
            else {
                QObject::connect(newArtillery, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了artillery";
                    closeCustomMenu();
                });
            }
            if (true) {
                QObject::connect(newBarracks, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了barracks";
                    closeCustomMenu();
                    tower = new BarracksTowerLv1();
                    tower->setPos(this->pos()+QPoint(78,70));
                    towerLevel=1;
                    towerType=3;
                    m_scene->addItem(tower);
                });
            }
            else {
                QObject::connect(newBarracks, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了barracks";
                    closeCustomMenu();
                });
            }
            if (false) {
                QObject::connect(newArcher, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了archer";
                    closeCustomMenu();
                    tower = new ArcherTowerLv1();
                    tower->setPos(this->pos()+QPoint(8,10));
                    towerLevel=1;
                    towerType=4;
                    m_scene->addItem(tower);
                });
            }
            else {
                QObject::connect(newArcher, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了archer";
                    closeCustomMenu();
                });
            }

            newMage->installEventFilter(this);
            newMage->setProperty("hoverBg", ":/images/mage_tower.png");
            newBarracks->installEventFilter(this);
            newBarracks->setProperty("hoverBg", ":/images/barracks_tower.png");
            newArcher->installEventFilter(this);
            newArcher->setProperty("hoverBg", ":/images/archer_tower.png");
            newArtillery->installEventFilter(this);
            newArtillery->setProperty("hoverBg", ":/images/artillery_tower.png");

        }
        else {
            m_range->setScale(tower->scope() / 200.0);
            centerPixmapItemAt(m_range, this->pos()+QPointF(50,40));
            QLabel *bg = new QLabel(menuFrame);
            bg->setGeometry(menuFrame->rect());   // 大小与菜单面板一致
            bg->setPixmap(QPixmap(":/images/circle.png"));  // 默认背景图片
            bg->move(QPoint(-23,-8));
            bg->lower();
            QPushButton *upgrade = new QPushButton(menuFrame);
            if (true) {
                upgrade->setIcon(QIcon(":/images/"
                                       "upgrade1"
                                       ".png"));
            }
            else {
                upgrade->setIcon(QIcon(":/images/"
                                       "upgrade0"
                                       ".png"));
            }
            upgrade->setIconSize(QSize(btnWidth, btnHeight));
            upgrade->setFixedSize(btnWidth, btnHeight);
            upgrade->setFlat(true);
            upgrade->move(marginX[4], marginY[4]);

            QLabel *upgradeLabel = new QLabel(menuFrame);
            upgradeLabel->setPixmap(QPixmap(":/images/box.png"));
            upgradeLabel->setAlignment(Qt::AlignCenter);
            upgradeLabel->setFixedSize(30, 15);
            upgradeLabel->move(QPoint(marginX[4]+10,marginY[4]+47));
            QLabel *upgradePrice = new QLabel(menuFrame);
            int price = tower->updateMoney();
            upgradePrice->setText(QString::number(price));
            upgradePrice->setStyleSheet("color:#FFD700; font: bold 10px; background: transparent;");
            upgradePrice->setAlignment(Qt::AlignCenter);
            upgradePrice->setFixedSize(30, 15);
            upgradePrice->move(QPoint(marginX[4]+10,marginY[4]+47));
            upgradePrice->raise();

            QPushButton *destroy = new QPushButton(menuFrame);
            destroy->setIcon(QIcon(":/images/"
                                   "destory"
                                   ".png"));
            destroy->setIconSize(QSize(btnWidth, btnHeight));
            destroy->setFixedSize(btnWidth, btnHeight);
            destroy->setFlat(true);
            destroy->move(marginX[5], marginY[5]);

            if (true) {
                QObject::connect(upgrade, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了upgrade";
                    closeCustomMenu();
                    // 在这里实现放置逻辑
                });
            }
            else  {
                QObject::connect(upgrade, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了upgrade";
                    closeCustomMenu();
                });
            }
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
                                       "reset"
                                       ".png"));
                reset->setIconSize(QSize(btnWidth, btnHeight));
                reset->setFixedSize(btnWidth, btnHeight);
                reset->setFlat(true);
                reset->move(marginX[6], marginY[6]);
                QObject::connect(reset, &QPushButton::clicked, this, [this](){
                    qDebug() << "选择了reset";
                    closeCustomMenu();
                    QPixmap rangePix(":/images/range.png");
                    QPointF center_pos=this->pos()+QPointF(50,40);
                    PointSelector *selector = new PointSelector(rangePix, center_pos, m_scene, this);
                    connect(selector, &PointSelector::pointSelected, this, [this](QPointF pos){
                        tower->setRallyPoint(pos);
                        // selector 会在信号发射后自动 deleteLater
                    });
                    // qDebug()<<"this->pos()"<<this->pos();
                });
            }
            upgrade->installEventFilter(this);
            upgrade->setProperty("hoverBg", "shuai");
        }

        m_currentMenuFrame = menuFrame;
        m_bgLabel = bgLabel;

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
        if (m_range) {
            m_range->setScale(0);
            m_range->scene()->update();
            delete m_range;
            m_range = nullptr;
        }
        m_customMenuProxy->deleteLater();
        m_customMenuProxy = nullptr;
    }
}