/***************************************************************************************
 * File: EmbeddedEllipticalCrackDialog.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the EmbeddedEllipticalCrackDialog class, a Qt dialog used to
 *    collect user input for defining an embedded elliptical crack. The dialog provides
 *    fields for geometry, loading, material parameters, and admissible/critical values,
 *    all arranged through a Qt Designer‑generated interface.
 *
 *    At this stage, the dialog serves strictly as a data‑entry component. No evaluation
 *    or propagation logic for embedded cracks has been implemented yet. When the dialog
 *    is accepted, MainWindow notifies the user that embedded crack propagation is not
 *    currently available.
 *
 * Key Responsibilities:
 *    - Construct and initialize the Qt Designer‑generated UI.
 *    - Manage lifetime of the UI object.
 *    - Allow MainWindow to detect acceptance of the dialog and act accordingly.
 *
 * Notes:
 *    - UI elements are defined in ui_EmbeddedEllipticalCrackDialog.h.
 *    - The corresponding class declaration is provided in EmbeddedEllipticalCrackDialog.h.
 *    - Embedded crack propagation routines will be added in a future update.
 *
 * License:
 *    Private engineering tool — not intended for external distribution.
 ***************************************************************************************/

#include "embeddedellipticalcrackdialog.h"
#include "ui_embeddedellipticalcrackdialog.h"

EmbeddedEllipticalCrackDialog::EmbeddedEllipticalCrackDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::EmbeddedEllipticalCrackDialog)
{
    ui->setupUi(this);
}

EmbeddedEllipticalCrackDialog::~EmbeddedEllipticalCrackDialog()
{
    delete ui;
}
