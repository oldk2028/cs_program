#include <QObject>
#include <QString>

class EventBus:public QObject{
public:
    static EventBus *instance();   //统一调用

//事件的类型和形参待补充
//考虑到视觉呈现，可能要把事件做细
signals:
    //游戏game
    void gameInitialized( ); //初始化
    void gameRequested( ); //请求打某一关
    void gameLoaded( ); //加载成功
    void gameStarted( ); //开始
    void gamePaused( ); //暂停
    void gameResumed( ); //继续
    void gameOver( ); //结束(或许可以是玩家点“返回菜单”)
    void gameRestart( ); //或许可以是玩家“重新开始”
    void gameWin( ); //胜利-结算、下一关解锁、历史成绩记录
    void gameLose( ); //失败-结算、重新开始

    //波wave
    void wavePrepared( ); //给玩家一个提示
    void waveStarted( );
    void waveChanged( );
    void waveProgress( ); //给玩家提示进度
    void waveFinishSpawning( ); //停止出怪
    void waveOver( ); //停止出怪且所有怪都死了，用于判断是否进入下一波/胜利
    void waveSpawnRequested( );

    //怪enemy
    void enemyCreated( ); //创建怪（或许可以用于计数/提醒玩家）
    void enemyEntered( ); //提示怪入场
    void enemyMoved( ); //怪移动（或许并不需要）
    void enemyReachedGoal( ); //怪到终点导致扣血
    void enemyDamaged( ); //怪受伤害(或许可以做伤害飘字)
    void enemyKilled( );  //怪被击杀
    void enemyRemoved( ); //容器中移除怪(如果实现计数)
    //怪被附加一些debuff，和debuff解除
    void enemySlowed( ); //减速
    void enemySlowedExpired( );
    void enemyStunned( ); //眩晕
    void enemyStunnedExpired( );
    void enemyPoisoned( ); //中毒
    void enemyPoisonedExpired( );

    //炮塔tower
    void towerRequested( ); //请求建塔
    void towerRejected( ); //用来提醒cd/金币不够/位置非法
    void towerPlaced( ); //成功建塔
    void towerSelected( ); //选中某个塔
    void towerDeselected( ); //取消选中
    void towerUpgradeRequested( ); //请求升级
    void towerUpgradeRejected( ); //提醒金币不够/已升到最高级
    void towerUpgraded( ); //成功升级
    void towerSold( ); //出售
    void towerTargetChanged( ); //改变攻击目标
    void towerAttackStarted( ); //开始攻击
    void towerCDStarted( ); //进cd
    void towerCDOver( ); //cd结束
    void towerAttackRangeShown( ); //显示攻击范围
    void towerAttackRangeHidden( ); //隐藏攻击范围

    //投掷物projectile
    void projectileCreated( ); //创建
    void projectileLaunched( ); //发射
    void projectileHit( ); //命中
    void projectileDeleted( ); //删除
    //可能的额外效果
    void projectileMissed( ); //如果敌人有闪避，或者投掷物到达之前敌人已经死了
    void projectileCriticalHit( ); //暴击

    //资源：金币、生命，或许可以有积分系统
    void goldAdded( ); //加钱
    void goldSpent( ); //花钱
    void goldNotEnough( ); //钱不够建塔/升级
    void liveLost( ); //掉血（可以蹦字）
    void liveRecover( ); //如果有回血道具
    
    //UI部分
    void messageRaised( ); //驱动消息提示(或许可以进一步细化消息类型)
    void menuRequested( ); //打开菜单(暂停)
    void menuClosed( );
    void settingsRequested( ); //打开设置
    void settingClosed( );
};