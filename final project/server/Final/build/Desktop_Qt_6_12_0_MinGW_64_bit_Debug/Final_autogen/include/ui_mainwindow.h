/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCharts/QChartView>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab1;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QHBoxLayout *horizontalLayout;
    QProgressBar *progressBar;
    QLCDNumber *lcdNumber;
    QHBoxLayout *horizontalLayout_3;
    QLabel *ledLabel;
    QLabel *ledTextLabel;
    QLabel *statusLabel;
    QWidget *tab2;
    QChartView *chartView;
    QWidget *tab3;
    QPushButton *btnApplyThreshold;
    QLabel *lblCurrentThreshold;
    QWidget *widget1;
    QHBoxLayout *horizontalLayout_4;
    QLabel *labelSet;
    QSlider *sliderThreshold;
    QSpinBox *spinThreshold;
    QWidget *tab4;
    QPushButton *btnFacebook;
    QPushButton *btnInstagram;
    QPushButton *btnLinkedIn;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(744, 537);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        centralwidget->setStyleSheet(QString::fromUtf8("QWidget#centralwidget {\n"
"	image: url(:/new/prefix1/Images and icons/Background.jpg);\n"
"    background-image: url(:/new/prefix1/Background.jpg);\n"
"}"));
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(20, 70, 691, 421));
        tabWidget->setStyleSheet(QString::fromUtf8("background-color: rgb(79, 79, 79);"));
        tabWidget->setTabsClosable(false);
        tab1 = new QWidget();
        tab1->setObjectName("tab1");
        widget = new QWidget(tab1);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(90, 40, 471, 271));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setSpacing(50);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label = new QLabel(widget);
        label->setObjectName("label");
        label->setFrameShape(QFrame::Shape::StyledPanel);
        label->setLineWidth(5);

        horizontalLayout_2->addWidget(label);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        progressBar = new QProgressBar(widget);
        progressBar->setObjectName("progressBar");
        progressBar->setValue(0);
        progressBar->setAlignment(Qt::AlignmentFlag::AlignBottom|Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft);
        progressBar->setTextVisible(true);

        horizontalLayout->addWidget(progressBar);

        lcdNumber = new QLCDNumber(widget);
        lcdNumber->setObjectName("lcdNumber");
        lcdNumber->setDigitCount(3);

        horizontalLayout->addWidget(lcdNumber);


        horizontalLayout_2->addLayout(horizontalLayout);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(27);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        ledLabel = new QLabel(widget);
        ledLabel->setObjectName("ledLabel");
        ledLabel->setMaximumSize(QSize(30, 30));
        ledLabel->setBaseSize(QSize(30, 30));

        horizontalLayout_3->addWidget(ledLabel);

        ledTextLabel = new QLabel(widget);
        ledTextLabel->setObjectName("ledTextLabel");

        horizontalLayout_3->addWidget(ledTextLabel);


        verticalLayout->addLayout(horizontalLayout_3);

        statusLabel = new QLabel(widget);
        statusLabel->setObjectName("statusLabel");

        verticalLayout->addWidget(statusLabel);

        tabWidget->addTab(tab1, QString());
        tab2 = new QWidget();
        tab2->setObjectName("tab2");
        chartView = new QChartView(tab2);
        chartView->setObjectName("chartView");
        chartView->setGeometry(QRect(40, 30, 591, 311));
        chartView->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 129, 66);"));
        tabWidget->addTab(tab2, QString());
        tab3 = new QWidget();
        tab3->setObjectName("tab3");
        btnApplyThreshold = new QPushButton(tab3);
        btnApplyThreshold->setObjectName("btnApplyThreshold");
        btnApplyThreshold->setGeometry(QRect(250, 140, 161, 41));
        lblCurrentThreshold = new QLabel(tab3);
        lblCurrentThreshold->setObjectName("lblCurrentThreshold");
        lblCurrentThreshold->setGeometry(QRect(250, 330, 201, 20));
        QFont font;
        font.setPointSize(11);
        lblCurrentThreshold->setFont(font);
        widget1 = new QWidget(tab3);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(120, 50, 451, 29));
        horizontalLayout_4 = new QHBoxLayout(widget1);
        horizontalLayout_4->setSpacing(7);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        labelSet = new QLabel(widget1);
        labelSet->setObjectName("labelSet");
        labelSet->setFont(font);

        horizontalLayout_4->addWidget(labelSet);

        sliderThreshold = new QSlider(widget1);
        sliderThreshold->setObjectName("sliderThreshold");
        sliderThreshold->setFont(font);
        sliderThreshold->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        sliderThreshold->setMaximum(100);
        sliderThreshold->setValue(40);
        sliderThreshold->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout_4->addWidget(sliderThreshold);

        spinThreshold = new QSpinBox(widget1);
        spinThreshold->setObjectName("spinThreshold");
        spinThreshold->setFont(font);
        spinThreshold->setStyleSheet(QString::fromUtf8("background-color: rgb(30, 30, 30);"));
        spinThreshold->setSuffix(QString::fromUtf8(""));
        spinThreshold->setMaximum(100);
        spinThreshold->setValue(40);

        horizontalLayout_4->addWidget(spinThreshold);

        tabWidget->addTab(tab3, QString());
        tab4 = new QWidget();
        tab4->setObjectName("tab4");
        tab4->setStyleSheet(QString::fromUtf8("qrc:/new/prefix1/Images and icons/linkedin.png"));
        btnFacebook = new QPushButton(tab4);
        btnFacebook->setObjectName("btnFacebook");
        btnFacebook->setGeometry(QRect(70, 110, 100, 100));
        btnFacebook->setStyleSheet(QString::fromUtf8("image: url(:/new/prefix1/Images and icons/facebook-app-symbol.png);"));
        btnInstagram = new QPushButton(tab4);
        btnInstagram->setObjectName("btnInstagram");
        btnInstagram->setGeometry(QRect(270, 110, 100, 100));
        btnInstagram->setStyleSheet(QString::fromUtf8("image: url(:/new/prefix1/Images and icons/instagram.png);"));
        btnLinkedIn = new QPushButton(tab4);
        btnLinkedIn->setObjectName("btnLinkedIn");
        btnLinkedIn->setGeometry(QRect(480, 110, 100, 100));
        btnLinkedIn->setStyleSheet(QString::fromUtf8("image: url(:/new/prefix1/Images and icons/linkedin.png);"));
        tabWidget->addTab(tab4, QString());
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);
        QObject::connect(progressBar, &QProgressBar::valueChanged, lcdNumber, qOverload<int>(&QLCDNumber::display));
        QObject::connect(sliderThreshold, &QSlider::valueChanged, spinThreshold, &QSpinBox::setValue);
        QObject::connect(spinThreshold, &QSpinBox::valueChanged, sliderThreshold, &QSlider::setValue);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Real Time Temperature", nullptr));
        ledLabel->setText(QString());
        ledTextLabel->setText(QCoreApplication::translate("MainWindow", "               LED Status: OFF", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "                        Waiting for client...", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab1), QCoreApplication::translate("MainWindow", "Tab 1", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab2), QCoreApplication::translate("MainWindow", "Tab 2", nullptr));
        btnApplyThreshold->setText(QCoreApplication::translate("MainWindow", "Apply Threshold", nullptr));
        lblCurrentThreshold->setText(QCoreApplication::translate("MainWindow", "Current threshold: -- \302\260C", nullptr));
        labelSet->setText(QCoreApplication::translate("MainWindow", "Set critical threshold (\302\260C):", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab3), QCoreApplication::translate("MainWindow", "Tab 3", nullptr));
        btnFacebook->setText(QString());
        btnInstagram->setText(QString());
        btnLinkedIn->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(tab4), QCoreApplication::translate("MainWindow", "Tab 4", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
