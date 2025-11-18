#include "serdialog.h"
#include "ui_serdialog.h"

SerDialog::SerDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SerDialog)
{
    ui->setupUi(this);
    // 初始设置向下查找为选中状态
    ui->rbDown->setChecked(true);
}

SerDialog::~SerDialog()
{
    delete ui;
}
QString SerDialog::getSearchText() const
{
    return ui->searchText->text();
}

bool SerDialog::isCaseSensitive() const
{
    return ui->cbcatch->isChecked();
}

bool SerDialog::isSearchDown() const
{
    return ui->rbDown->isChecked();
}

void SerDialog::on_btFind_clicked()
{
    QString text = getSearchText();
    if (text.isEmpty()) {
        return;
    }
    emit findNext(text, isCaseSensitive(), isSearchDown());
}

void SerDialog::on_btCancel_clicked()
{
    reject();
}
