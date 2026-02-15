#-------------------------------------------------
#
# Project created by QtCreator 2020-05-02T10:30:32
#
#-------------------------------------------------

QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

VERSION = 1.0.0.1
QMAKE_TARGET_COMPANY = AlexA Co
QMAKE_TARGET_PRODUCT = ServerShipBattle
QMAKE_TARGET_DESCRIPTION = Description of the project
QMAKE_TARGET_COPYRIGHT = Andrey Alekseev

TARGET = Server_Ship_Battle
TEMPLATE = app

win32:RC_ICONS +=Server.ico

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        main.cpp \
        server_ship_battle.cpp \
    multy_server.cpp \
    client.cpp

HEADERS += \
    multy_server.h \
    client.h \
    server_ship_battle.h

FORMS += \
        server_ship_battle.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc
