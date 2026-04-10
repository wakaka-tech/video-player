#include "videoplayer.h"
#include "ui_videoplayer.h"
#include<QDir>
#include<QSize>

#include<QFileDialog>
#include<QMessageBox>
#include<QAbstractSlider>
#include<QSlider>
#include<QTimer>

#include<QPropertyAnimation>
VideoPlayer::VideoPlayer(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::VideoPlayer)
    ,player(new QMediaPlayer(this))
    ,videoWidget(new QVideoWidget(this))
    ,outPut(new QAudioOutput(this))
    ,m_timer(new QTimer(this))
{
    ui->setupUi(this);
    //ui->playState->setIcon(QIcon(":/Resources/play.svg"));
    videoWidget->setParent(ui->widget);//设置父亲为控件
    videoWidget->setGeometry(ui->widget->rect());//将视频放置到空间大小的合适位置
    player->setVideoOutput(videoWidget);//设置播放控件

    player->setAudioOutput(outPut);//设置视频声音
    ui->horizontalSlider_2->setValue(50);
    outPut->setVolume(0.5);  // 0.5 = 50% 音量

    /*******************定时器********************/

    // 设置定时器周期：100ms（每秒更新10次，视觉更流畅）
    m_timer->setInterval(100);
    // 绑定定时器槽函数：定时器触发时更新当前时间
    connect(m_timer, &QTimer::timeout, this, &VideoPlayer::updateCurrentPlayTime);

    connect(ui->horizontalSlider_2, &QSlider::valueChanged,this,&VideoPlayer::sound_change);
    connect(videoWidget,&QVideoWidget::fullScreenChanged,this,&VideoPlayer::screenChanged);
    setVideoItem();

}

VideoPlayer::~VideoPlayer()
{
    delete ui;
}

void VideoPlayer::on_lastView_2_clicked()
{
    filePath =QFileDialog::getOpenFileName(this,
            "请选择一个文件打开",
            QDir::homePath(),
            "视频文件 (*.mp4 *.avi *.mkv);;所有文件 (*.*)");
    if(filePath.isEmpty()){
        qDebug()<<"选择文件路径出错";
        QMessageBox::warning(this,"警告","文件打开失败");
        return;
    }
    qDebug()<<"打开文件成功";
    player->setSource(QUrl(filePath));
    player->play();
    qDebug() << "成功选择文件：" << filePath;
    QMessageBox::information(this, "提示", "视频文件加载成功，开始播放");
    ui->playState->setIcon(QIcon(":/Resources/pause.svg"));
    m_timer->start();
    //updateCurrentPlayTime();

}

//设置声音
void VideoPlayer::sound_change()
{
    qDebug()<<"声音变化改变";
    ui->horizontalSlider_2->setRange(0, 100);//设置水平声音条范围为0--100
    double range=ui->horizontalSlider_2->value(); //获取水平声音条数值
    outPut->setVolume(range/100);//将水平声音条更改为0--1之间
}

//视频暂停与播放控制
void VideoPlayer::on_playState_clicked()
{//暂停视频
    if(player->isPlaying()){
        ui->playState->update();
        //ui->playState->setIconSize(QSize(30,30));
        //ui->playState->setStyleSheet("#playState{image: url(:/Resources/play.svg);}");
        ui->playState->setIcon(QIcon(":/Resources/play.svg"));
        player->pause();
        m_timer->stop();//关闭定时器

    }else if(!player->isPlaying()){
        ui->playState->update();
        //ui->playState->setIconSize(QSize(30,30));
        //ui->playState->setStyleSheet("#playState{image: url(:/Resources/pause.svg);}");
        ui->playState->setIcon(QIcon(":/Resources/pause.svg"));
        player->play();
        m_timer->start();//开启定时器

    }
    if(player->mediaStatus() ==QMediaPlayer::EndOfMedia){
        qDebug()<<"视频播放完毕";
        ui->playState->update();

        ui->playState->setIcon(QIcon(":/Resources/play.svg"));
    }
}
//视频音量控制
void VideoPlayer::on_soundVolume_clicked()
{
    if(noSound){
        ui->playState->update(); // 同样直接调用
        ui->soundVolume->setIcon(QIcon(":/Resources/sounds.svg"));
        noSound=false;
        outPut->setVolume(0.5);
        ui->horizontalSlider_2->setValue(50);

    }else if(!noSound){
        ui->playState->update(); // 同样直接调用
        ui->soundVolume->setIcon(QIcon(":/Resources/静音.svg"));
        noSound=true;
        outPut->setVolume(0);
        ui->horizontalSlider_2->setValue(0);
    }
}

//视频播放进度
void VideoPlayer::updateCurrentPlayTime()
{
    qDebug()<<"更新开始时间，函数";
    //开始时间Label
    qint64 startTime=player->position();
    qint64 startTotalSecond=startTime/1000;
    int startSecond=startTotalSecond%60;
    int startMinute=(startTotalSecond%3600)/60;
    int startHour=startTotalSecond/3600;
    QString startTimeStr;
    if(startHour>0){
        startTimeStr=QString("%1:%2:%3").arg(startHour).arg(startMinute).arg(startSecond);
    }else{
        startTimeStr=QString("%1:%2").arg(startMinute).arg(startSecond);
    }
    ui->label->setText(startTimeStr);

    //视频总共时间
    qint64 totalTime=player->duration();
    qint64 totalSecond=totalTime/1000;
    int second=totalSecond%60;
    int minute=(totalSecond%3600)/60;
    int hours=totalSecond/60;
    QString timeStr;
    if(hours>0){
        timeStr=QString("%1:%2:%3").arg(hours).arg(minute).arg(second);
    }else{
        timeStr=QString("%1:%2").arg(minute).arg(second);
    }
    ui->label_2->setText(timeStr);
    qDebug()<<"毫秒数："<<timeStr;

    //ui->horizontalSlider->setTickInterval(0);
    ui->horizontalSlider->setValue(startTime);//设置视频进度条随时间的更新位置
    ui->horizontalSlider->setMaximum(totalTime);//设置进度条最大值
}

//设置播放视频目录Item
void VideoPlayer::setVideoItem()
{
    QDir videoDir("C:/QTCode/VideoPlayer/Resources/videoResources");
    QStringList strLIstFilter{"*.mp4","avi","mkv"};
    auto fileInfoList=videoDir.entryInfoList(strLIstFilter);
    for(auto&info:fileInfoList){
        qDebug()<<"视频文件名："<<info;
        qDebug()<<"视频文件后缀名称："<<info.suffix();
        qDebug()<<"视频文件名称："<<info.baseName();



        m_item=new QListWidgetItem(info.baseName());
        m_item->setData(Qt::UserRole,info.absoluteFilePath());
        m_item->setSizeHint(QSize(ui->listWidget->width(),60));
        ui->listWidget->addItem(m_item);
    }
}

//全屏
void VideoPlayer::on_fullScreen_clicked()
{
    qDebug()<<"点击全屏按钮";
    // 1. 判断当前是否为全屏状态
    if(videoWidget->isFullScreen()) {
        // ========== 退出全屏逻辑 ==========
        videoWidget->setFullScreen(false); // 核心：退出全屏 - 已启用
        ui->listWidget->show(); // 退出全屏后显示listWidget
        // 将视频控件适配到非全屏容器widget的尺寸
        videoWidget->setGeometry(ui->widget->rect());
    } else {
        // ========== 进入全屏逻辑 ==========
        videoWidget->setFullScreen(true); // 核心：进入全屏 - 已启用
        ui->listWidget->hide(); // 全屏时隐藏listWidget
        videoWidget->setGeometry(ui->widget_6->rect()); // 适配全屏容器widget_6的尺寸
        ui->widget_3->show();
    }
    // 强制刷新布局和控件，确保尺寸即时生效
    videoWidget->repaint();
}

//显示列表，并移动列表动画
void VideoPlayer::on_listWidgetState_clicked()
{
    qDebug() << "clicked play list";
    if (ui->listWidget->isHidden())
    {
        ui->listWidget->show();

        auto animation = new QPropertyAnimation(ui->listWidget, "pos");
        QPoint startPos = ui->listWidget->pos();
        startPos.setX(ui->listWidget->pos().x() + ui->listWidget->width());
        animation->setStartValue(startPos);

        animation->setEndValue(ui->listWidget->pos());
        animation->setDuration(800);
        animation->start();
    }
    else
    {
        auto animation = new QPropertyAnimation(ui->listWidget, "pos");
        QPoint startPos = ui->listWidget->pos();
        animation->setStartValue(startPos);

        QPoint endPos = ui->listWidget->pos();
        endPos.setX(ui->listWidget->pos().x() + ui->listWidget->width());
        animation->setEndValue(endPos);
        //ui->widget->setMaximumWidth(ui->listWidget->width()+ui->widget->width());
        animation->setDuration(800);
        animation->start();

        // 连接动画完成信号，在动画完成后再隐藏控件
        connect(animation, &QPropertyAnimation::finished, [this]() {
            ui->listWidget->hide();
        });
        animation->start(QAbstractAnimation::DeleteWhenStopped);
    }
}

//判断是否是全屏
void VideoPlayer::screenChanged(bool isFull)
{
    if(isFull) {
        // ========== 退出全屏逻辑 ==========
        //videoWidget->setFullScreen(false); // 核心：退出全屏
        ui->listWidget->show(); // 退出全屏后显示listWidget
        // 将视频控件适配到非全屏容器widget的尺寸
        videoWidget->setGeometry(ui->widget->rect());
    } else {
        // ========== 进入全屏逻辑 ==========
        ui->listWidget->hide(); // 全屏时隐藏listWidget
        videoWidget->setGeometry(ui->widget_6->rect()); // 适配全屏容器widget_6的尺寸
        //videoWidget->setFullScreen(true); // 核心：进入全屏（取消注释！）
    }
    // 强制刷新布局和控件，确保尺寸即时生效
    videoWidget->repaint();
}

void VideoPlayer::on_listWidget_clicked(const QModelIndex &index)
{
    // qDebug()<<"clicked number item is："<<index;
    // qDebug()<<"data:"<<index.data();
    // qDebug()<<"row"<<index.row();
    // qDebug()<<"column"<<index.column();
    QDir videoDir("C:/QTCode/VideoPlayer/Resources/videoResources");
    // 2. 获取点击item的文本（假设item文本是视频文件名，比如 "test.mp4"）
    QString videoFileName = index.data(Qt::DisplayRole).toString();
    if (videoFileName.isEmpty()) {
        qDebug() << "选中的item文本为空";
        return;
    }
    // 3. 拼接完整的视频文件路径
    QString videoFilePath = videoDir.absoluteFilePath(videoFileName+".mp4");
    qDebug()<<videoFilePath;
    player->setSource(QUrl(videoFilePath));
    player->play();
    ui->playState->setIcon(QIcon(":/Resources/pause.svg"));
    m_timer->start();
}

//点击下一个视频
void VideoPlayer::on_nextView_clicked()
{
    QDir videoDir("C:/QTCode/VideoPlayer/Resources/videoResources");
    QList<QString> videoList={"horizon_video","video_anan","video_anan1","video_anan2","video_youyou"};
    QString nextVideo=videoList[(currentVideo_id+1)%5];
    currentVideo_id+=1;
   QString videoFilePath= videoDir.absoluteFilePath(nextVideo+".mp4");
    player->setSource(QUrl(videoFilePath));
    player->play();
    ui->playState->setIcon(QIcon(":/Resources/pause.svg"));
    m_timer->start();
}


void VideoPlayer::on_lastView_clicked()
{
    QDir videoDir("C:/QTCode/VideoPlayer/Resources/videoResources");
    QList<QString> videoList={"horizon_video","video_anan","video_anan1","video_anan2","video_youyou"};
    if(currentVideo_id-1<0){
        currentVideo_id+=5;
    }

    QString nextVideo=videoList[(currentVideo_id-1)%5];
    currentVideo_id-=1;
    QString videoFilePath= videoDir.absoluteFilePath(nextVideo+".mp4");
    player->setSource(QUrl(videoFilePath));
    player->play();
    ui->playState->setIcon(QIcon(":/Resources/pause.svg"));
    m_timer->start();
}

