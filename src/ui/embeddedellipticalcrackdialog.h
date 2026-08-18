/***************************************************************************************
* File: EmbeddedEllipticalCrackDialog.h
* Author: Ovidiu Apostol
*
* Description:
*    Declaration of the EmbeddedEllipticalCrackDialog class, a Qt dialog used to
*    collect user input for defining an embedded elliptical crack and its associated
*    geometry, loading, material, and admissible/critical parameters.
*
*    The dialog provides a structured interface for entering all numerical values
*    required to describe an embedded crack configuration. Unlike the surface crack
*    dialog, no propagation or evaluation logic has been implemented yet for embedded
*    cracks. The dialog currently serves only as a data‑entry interface.
*
* Key Responsibilities:
*    - Present Qt Designer‑generated widgets for entering crack geometry, plate
*      dimensions, loading values, material constants, and admissible limits.
*    - Allow MainWindow to detect acceptance of the dialog and notify the user that
*      embedded crack propagation is not yet implemented.
*    - Provide a foundation for future expansion when embedded crack propagation
*      routines are added to the fatigue analysis engine.
*
* Notes:
*    - UI elements are defined in ui_EmbeddedEllipticalCrackDialog.h.
*    - Implementation logic is provided in EmbeddedEllipticalCrackDialog.cpp.
*    - Embedded crack propagation functionality will be added in a future update.
*
* License:
*    Private engineering tool — not intended for external distribution.
***************************************************************************************/

#ifndef EMBEDDEDELLIPTICALCRACKDIALOG_H
#define EMBEDDEDELLIPTICALCRACKDIALOG_H

#include <QDialog>

namespace Ui {
class EmbeddedEllipticalCrackDialog;
}

class EmbeddedEllipticalCrackDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EmbeddedEllipticalCrackDialog(QWidget *parent = nullptr);
    ~EmbeddedEllipticalCrackDialog();

private:
    Ui::EmbeddedEllipticalCrackDialog *ui;
};

#endif // EMBEDDEDELLIPTICALCRACKDIALOG_H
