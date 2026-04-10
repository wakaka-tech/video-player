#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QMainWindow>
#include<QMediaPlayer>//Qt 多媒体模块的核心类，用于控制媒体文件的播放、暂停、停止、跳转等操作，支持音频、视频文件的播放逻辑管理。
/*专门用于显示视频画面的组件，需要配合QMediaPlayer使用（将QMediaPlayer的视频输出绑定到该组件），实现视频播放的可视化界面。*/
#include<QVideoWidget>//Qt 提供的专门用于显示视频画面的可视化控件，承接QMediaPlayer的视频输出，把解码后的视频帧渲染到 Qt 界面上
#include<QFileDevice>
#include<QAudioOutput>//用于管理QMediaPlayer的音频播放设备、音量等音频相关参数

#include<QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class VideoPlayer;
}
QT_END_NAMESPACE

class VideoPlayer : public QMainWindow
{
    Q_OBJECT

public:
    VideoPlayer(QWidget *parent = nullptr);
    ~VideoPlayer();

private slots:
    void on_lastView_2_clicked();

    void on_playState_clicked();


    void on_fullScreen_clicked();

    void on_soundVolume_clicked();

    void on_listWidget_clicked(const QModelIndex &index);

    void on_listWidgetState_clicked();
    void on_nextView_clicked();

    void on_lastView_clicked();

private:
    Ui::VideoPlayer *ui;
    void sound_change();
    void screenChanged(bool isFull);

    void updateCurrentPlayTime();
    void setVideoItem();
private:
    QString filePath="";
    QMediaPlayer *player;
    QVideoWidget*videoWidget;
    QAudioOutput *outPut;
    QTimer *m_timer;
    bool noSound=false;
    QListWidgetItem*m_item;

    int currentVideo_id=0;
};
#endif // VIDEOPLAYER_H
