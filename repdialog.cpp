#include "repdialog.h"
#include "ui_repdialog.h"

RepDialog::RepDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RepDialog)
{
    ui->setupUi(this);
}

RepDialog::~RepDialog()
{
    delete ui;
}

QString RepDialog::getSearchText() const
{
    return ui->searchText->text();
}

QString RepDialog::getReplaceText() const
{
    return ui->lineEdit->text();
}

bool RepDialog::isCaseSensitive() const
{
    return ui->cbcatch->isChecked();
}

bool RepDialog::isSearchDown() const
{
    return ui->rbDown->isChecked();
}

void RepDialog::on_btFind_clicked()
{
    QString search = getSearchText();
    if (search.isEmpty()) return;
    emit findNext(search, isCaseSensitive(), isSearchDown());
}

void RepDialog::on_btReplace_clicked()
{
    QString search = getSearchText();
    QString replace = getReplaceText();
    if (search.isEmpty()) return;
    emit replaceCurrent(search, replace, isCaseSensitive(), isSearchDown());
}

void RepDialog::on_btReplaceAll_clicked()
{
    QString search = getSearchText();
    QString replace = getReplaceText();
    if (search.isEmpty()) return;
    emit replaceAll(search, replace, isCaseSensitive());
}

void RepDialog::on_btCancel_clicked()
{
    reject();
}
