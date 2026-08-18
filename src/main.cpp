/***************************************************************************************
* File: main.cpp
* Author: Ovidiu Apostol
*
* Description:
*    Entry point of the application. Initializes the Qt framework, creates the main
*    application window, and starts the event loop. All UI interaction and simulation
*    logic are handled by MainWindow and its associated dialogs.
*
* License:
*    Private engineering tool — not intended for external distribution.
***************************************************************************************/
#include "mainwindow.h"
#include <QApplication>

/****************************************************************************************
* main
* Initializes the Qt application object, constructs the main window, displays it, and
* enters the Qt event loop. The event loop processes user interaction, window events,
* and simulation callbacks until the application is closed.
****************************************************************************************/
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);   // Qt application context
    MainWindow w;                 // main application window
    w.show();                     // display the window
    return a.exec();              // start event loop
}

