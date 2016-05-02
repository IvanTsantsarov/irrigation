#-------------------------------------------------
#
# Project created by QtCreator 2016-04-30T13:14:49
#
#-------------------------------------------------

QT       += core gui svg xml

CONFIG += c++11

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ../irrigation_bin/irrigation
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    scene.cpp \
    xml.cpp \
    common.cpp \
    parcel.cpp

HEADERS  += mainwindow.h \
    scene.h \
    xml.h \
    common.h \
    parcel.h

FORMS    += mainwindow.ui

CONFIG += mobility
MOBILITY = 

DISTFILES += \
    tinysvg/Makefile \
    trash.txt

