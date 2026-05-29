#ifndef WOLF_H
#define WOLF_H

#include "base_enemy.h"

class Wolf : public BaseEnemy
{
public:
    explicit Wolf(QGraphicsItem *parent = nullptr);

protected:
    void loadFrames() override;

private:
    QPixmap wolfFrame(int x, int y, int w, int h) const;
};

#endif // WOLF_H
