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
#include "pembeddedcrack.h"

namespace Ui {
class EmbeddedEllipticalCrackDialog;
}

class EmbeddedEllipticalCrackDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EmbeddedEllipticalCrackDialog(QWidget *parent = nullptr);
    ~EmbeddedEllipticalCrackDialog();

    // Geometry getters
    double MinorAxis2A() const;      // small axis "2a"
    double MajorAxis2C() const;      // large axis "2c"

    // Plate dimensions
    double PlateThickness() const;   // plate thickness B
    double PlateWidth() const;       // plate width W
    double Ligament() const;         //embedded "depth" of the crack

    // Loading values
    double MembraneMin() const;
    double MembraneMax() const;
    double BendingMin() const;
    double BendingMax() const;

    // Admissible crack limits
    double AdmissibleA() const;
    double AdmissibleC() const;

    // Critical stress intensity factor
    double CriticalKI() const;

    // Material constants (Paris law)
    double MaterialC() const;
    double MaterialM() const;

    // Crack instance configured when dialog is accepted
    PEmbeddedCrack crack;

public slots:
    // Slot triggered when the user presses OK; transfers UI values into 'crack'
    void onAccepted();
private:
    Ui::EmbeddedEllipticalCrackDialog *ui;
};

#endif // EMBEDDEDELLIPTICALCRACKDIALOG_H
