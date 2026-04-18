QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++20

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    client/ui/chat.cpp \
    client/ui/login.cpp \
    client/ui/main.cpp \
    client/ui/mainwindow.cpp \
    client/ui/settings.cpp \
    client/network/network_manager.cpp \
    client/json/message_manager.cpp

HEADERS += \
    client/ui/chat.h \
    client/ui/login.h \
    client/ui/mainwindow.h \
    client/ui/settings.h \
    client/network/network_manager.h \
    client/json/message_manager.h

FORMS += \
    client/ui/chat.ui \
    client/ui/login.ui \
    client/ui/mainwindow.ui \
    client/ui/settings.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
