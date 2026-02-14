#include <QCoreApplication>
#include <QApplication>
#include <QPushButton>
#include <QPixmap>
#include <iostream>
#include <QPainter>
#include <QPaintEvent>
#include <QTimer>
#include <QMediaPlayer>
#include <QUrl>
#include <QAudioOutput>
#include <QSoundEffect>

class ImageButton : public QPushButton {

public:
    ImageButton() = default;

    ImageButton(QWidget *parent);

    void paintEvent(QPaintEvent *e) override;

    QSize sizeHint() const override;

    QSize minimumSizeHint() const override;

    void keyPressEvent(QKeyEvent *e) override;


protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

public slots:
    void setUp();

    void setDown();

private:
    QPixmap mButtonCurrentPixmap;
    QPixmap mButtonDownPixmap;
    QPixmap mButtonUpPixmap;
    bool isButtonDown = false;
    QSoundEffect *clickSound;
};

ImageButton::ImageButton(QWidget *parent) : QPushButton(parent)
{
    setToolTip("Stop");
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    mButtonUpPixmap = QPixmap(":/images/button_up.png");
    mButtonDownPixmap = QPixmap(":/images/button_down.png");
    mButtonCurrentPixmap = mButtonUpPixmap;

    clickSound = new QSoundEffect(this);
    clickSound->setSource(QUrl("qrc:/sounds/clicking_sound.wav"));
    clickSound->setVolume(1.0f);
}


void ImageButton::paintEvent(QPaintEvent *e) {
    QPainter p(this);
    p.drawPixmap(e->rect(), mButtonCurrentPixmap);
}

QSize ImageButton::sizeHint() const {
    return QSize(100, 100);
}

QSize ImageButton::minimumSizeHint() const {
    return sizeHint();
}

void ImageButton::keyPressEvent(QKeyEvent *e) {
    setDown();
}

void ImageButton::setDown() {
    mButtonCurrentPixmap = mButtonDownPixmap;
    update();
    QTimer::singleShot(100, this, &ImageButton::setUp);
}

void ImageButton::setUp() {
    mButtonCurrentPixmap = mButtonUpPixmap;
    update();
}
void ImageButton::mousePressEvent(QMouseEvent *event)
{
    mButtonCurrentPixmap = mButtonDownPixmap;
    update();

    clickSound->play();

    QPushButton::mousePressEvent(event);
}

void ImageButton::mouseReleaseEvent(QMouseEvent *event)
{
    mButtonCurrentPixmap = mButtonUpPixmap;
    update();

    QPushButton::mouseReleaseEvent(event);
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    ImageButton redButton(nullptr);
    redButton.setFixedSize(200, 200);
    redButton.move(0, 0);
    redButton.show();
    return app.exec();
}
