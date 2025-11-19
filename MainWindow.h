#pragma once

#include <QMainWindow>
#include <QPainter>
#include <QPolygon>
#include <QTimer>
#include <QMouseEvent>

#include <stdlib.h>

#include <iostream>

#include "la.cpp"


#define Mesh std::vector<V2>

Mesh mesh = {
    { -50, -50 },
    { -50, 50 },
    { 50, 50 },
    { 50, -50 },
};

typedef struct {
    Mesh *mesh;

    V2 position;
    V2 velocity;
    V2 acceleration;

    float rotation;
    float rotationVelocity;

    V2 scale;

    V3 color;
} GameObject;


float randomFloat(unsigned int *seed, float min, float max) {
    int value = rand_r(seed);
    float z = (float)value / (float)RAND_MAX;
    z *= (max - min);
    z += min;
    return z;
}



class MainWindow : public QMainWindow
{
    // Q_OBJECT

public:
    unsigned int seed;
    QTimer *timer;
    MainWindow() {
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &MainWindow::onFrame);
        timer->start(16);  
    }

protected:
    std::vector<GameObject> gos = {
    };

    void paintEvent(QPaintEvent *event) override {
        QPainter painter(this);

        painter.setPen(Qt::black);


        for(auto &go : gos) {
            painter.setBrush(QColor(go.color.x, go.color.y, go.color.z));

            M3 m_scale = M3_from_scale(go.scale);
            M3 m_rotation = M3_from_rotation(go.rotation);
            M3 m_position = M3_from_translation(go.position);

            M3 transform = multiply_M3_M3(m_position, multiply_M3_M3(m_rotation, m_scale));

            QPolygon polygon;
            for(auto vertex : *go.mesh) {
                V2 transformedPoint = V2_from_V3(multiply_M3_V3(transform, V3_from_V2_point(vertex)));
                polygon << QPoint(transformedPoint.x, transformedPoint.y);
            }
            painter.drawPolygon(polygon);
        }
    }

    void mousePressEvent(QMouseEvent *event) {
        QPoint pos = event->pos();
        float x = (float)pos.x();
        float y = (float)pos.y();

        GameObject go = {
            .mesh = &mesh,

            .position = { x, y },
            .velocity = { randomFloat(&seed, -2, 2), randomFloat(&seed, -2, 2) },
            .acceleration = { randomFloat(&seed, -0.01, 0.01), randomFloat(&seed, -0.01, 0.01) },

            .rotation = 0,
            .rotationVelocity = randomFloat(&seed, -0.1, 0.1),

            .scale = { randomFloat(&seed, 0.3, 2), randomFloat(&seed, 0.3, 2) },

            .color = { randomFloat(&seed, 0, 255), randomFloat(&seed, 0, 255), randomFloat(&seed, 0, 255) }
        };

        gos.push_back(go);
    }

    void onFrame() {
        for(auto &go : gos) {
            go.position.x += go.velocity.x;
            go.position.y += go.velocity.y;

            go.velocity.x += go.acceleration.x;
            go.velocity.y += go.acceleration.y;

            go.rotation += go.rotationVelocity;
        }

        update();
    }
};
