/**
 * @file main.cpp
 * @brief Entry point for the Culinary Science application.
 *
 * @author Garnet Jensen
 * @version 04.14.2026
 */

#include "mainwindow.h"

#include <QApplication>
#include <QAudioOutput>
#include <QAbstractButton>
#include <QEvent>
#include <QFont>
#include <QFontDatabase>
#include <QKeyEvent>
#include <QMediaPlayer>
#include <QMouseEvent>
#include <QUrl>

namespace {
class ButtonClickSoundFilter : public QObject
{
public:
	explicit ButtonClickSoundFilter(QObject *parent = nullptr)
		: QObject(parent)
	{
		m_audioOutput = new QAudioOutput(this);
		m_audioOutput->setVolume(0.75f);

		m_player = new QMediaPlayer(this);
		m_player->setAudioOutput(m_audioOutput);
		m_player->setSource(QUrl("qrc:/ElevenLabs_Quick_mouse_click,_gaming_selection.mp3"));
	}

protected:
	bool eventFilter(QObject *watched, QEvent *event) override
	{
		auto *button = qobject_cast<QAbstractButton *>(watched);
		if (!button || !button->isEnabled()) {
			return QObject::eventFilter(watched, event);
		}

		if (event->type() == QEvent::MouseButtonPress) {
			auto *mouseEvent = static_cast<QMouseEvent *>(event);
			if (mouseEvent->button() == Qt::LeftButton) {
				playClickSound();
			}
		} else if (event->type() == QEvent::KeyPress) {
			auto *keyEvent = static_cast<QKeyEvent *>(event);
			const int key = keyEvent->key();
			if (key == Qt::Key_Space || key == Qt::Key_Return || key == Qt::Key_Enter) {
				playClickSound();
			}
		}

		return QObject::eventFilter(watched, event);
	}

private:
	void playClickSound()
	{
		if (!m_player) {
			return;
		}

		if (m_player->playbackState() == QMediaPlayer::PlayingState) {
			m_player->stop();
		}

		m_player->setPosition(0);
		m_player->play();
	}

	QMediaPlayer *m_player = nullptr;
	QAudioOutput *m_audioOutput = nullptr;
};
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

	auto *clickSoundFilter = new ButtonClickSoundFilter(&a);
	a.installEventFilter(clickSoundFilter);

    QFontDatabase::addApplicationFont(":/fonts/Montserrat-Regular.ttf");
    QFontDatabase::addApplicationFont(":/fonts/Montserrat-Bold.ttf");
    QFont appFont("Montserrat", 10);
    appFont.setStyleStrategy(QFont::PreferAntialias);
    a.setFont(appFont);
    MainWindow w;
    w.show();
    return a.exec();
}
