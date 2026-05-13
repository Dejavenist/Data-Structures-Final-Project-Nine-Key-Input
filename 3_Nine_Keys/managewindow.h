#ifndef MANAGEWINDOW_H
#define MANAGEWINDOW_H

#include <QWidget>
#include "triemanager.h"

namespace Ui {
class ManageWindow;
}

class ManageWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ManageWindow(TrieManager* manager, QWidget *parent = nullptr);
    ~ManageWindow();

private slots:
    void onSubmitClicked();
    void appendOutput(const QString& text);

private:
    Ui::ManageWindow *ui;
    TrieManager* trieManager;
    
    void handleAdd(const QString& input);
    void handleModify(const QString& input);
    void handleDelete(const QString& input);
    void handleQuery();
    void handleDigitQuery(const QString& input);
    void handleRegexQuery(const QString& input);
    void handlePrefixQuery(const QString& input);
    void handleQueryAll();
};

#endif // MANAGEWINDOW_H 