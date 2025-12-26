

#include <QApplication>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QLabel>

#include "openglwidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    OpenGLWidget widget;
    widget.resize(800, 600);
    widget.setWindowTitle("OpenGL Phong Lighting");
    widget.show();
    // Separate control window
    QWidget controlWindow;
    controlWindow.setWindowTitle("Controls");
    controlWindow.resize(300, 400);

    QVBoxLayout *layout = new QVBoxLayout(&controlWindow);

    // Add controls
    QPushButton *light1 = new QPushButton("Toggle Light 1");
    QPushButton *light2 = new QPushButton("Toggle Light 2");
    QPushButton *bumpMappin = new QPushButton("Toggle bumpmapping");

    QSlider *bumpSlider = new QSlider(Qt::Horizontal);
    bumpSlider->setRange(0, 50);
    bumpSlider->setValue(10);
    QLabel *bumpLabel = new QLabel("Bump Strength: 1.0");

    layout->addWidget(new QLabel("Lighting:"));
    layout->addWidget(light1);
    layout->addWidget(light2);

    layout->addWidget(new QLabel("Bump Mapping:"));
    layout->addWidget(bumpMappin);

    layout->addWidget(bumpLabel);
    layout->addWidget(bumpSlider);
    layout->addStretch();

    // Connect signals
    QObject::connect(light1, &QPushButton::clicked, &widget, &OpenGLWidget::toggleLight1);
    QObject::connect(light2, &QPushButton::clicked, &widget, &OpenGLWidget::toggleLight2);
    QObject::connect(bumpMappin, &QPushButton::clicked, &widget, &OpenGLWidget::toggleBump);

    QObject::connect(bumpSlider, &QSlider::valueChanged, [&widget, bumpLabel](int val) {
        float strength = val / 10.0f;
        widget.setBumpStrength(strength);
        bumpLabel->setText(QString("Bump Strength: %1").arg(strength, 0, 'f', 1));
    });

    controlWindow.show();

    return app.exec();
}
