QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    dialogueinfo.cpp \
    main.cpp \
    mainmap.cpp \
    mainwindow.cpp \
    meetingpanel.cpp \
    mybutton.cpp \
    mystruct.cpp \
    scalemap.cpp \
    schedulepanel.cpp \
    searchresult.cpp \
    sitesearch.cpp \
    startpage.cpp

HEADERS += \
    dialogueinfo.h \
    mainmap.h \
    mainwindow.h \
    meetingpanel.h \
    mybutton.h \
    mystruct.h \
    scalemap.h \
    schedulepanel.h \
    searchresult.h \
    sitedata.h \
    sitesearch.h \
    startpage.h

FORMS += \
    dialogueinfo.ui \
    mainmap.ui \
    mainwindow.ui \
    meetingpanel.ui \
    schedulepanel.ui \
    searchresult.ui \
    sitesearch.ui \
    startpage.ui

TRANSLATIONS += \
    homework_zh_CN.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    pic.qrc
