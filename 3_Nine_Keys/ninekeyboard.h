#ifndef NINEKEYBOARD_H
#define NINEKEYBOARD_H

#include <QWidget>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QListWidget>
#include "triemanager.h"

namespace Ui {
class NineKeyBoard;
}

class NineKeyBoard : public QWidget
{
    Q_OBJECT

public:
    explicit NineKeyBoard(TrieManager* manager, QWidget *parent = nullptr);
    ~NineKeyBoard();

private slots:
    void onNumberClicked();
    void onDeleteClicked();
    void onClearClicked();
    void onSpaceClicked();
    void onEnterClicked();
    void onManageClicked();
    void onSuggestionClicked(QListWidgetItem* item);
    void onSwitchClicked();
    void onPlusClicked();
    void onMinusClicked();
    void onStarClicked();
    void onQuestionClicked();

    void on_btnPlus_clicked();

private:
    Ui::NineKeyBoard *ui;
    TrieManager* trieManager;
    QString currentDigits;
    bool isNumberMode;
    
    void updateSuggestions();
    void setupKeyboard();
    void updateButtonText();
    void generatePrefixes(const QString& current, const QString& letters, 
                         int targetLength, QSet<QString>& result);
    
    void generatePatterns(const QString& input, QStringList& patterns);
    void updateRegexResults(const QString& input);
    void generateCombinations(const QString& current, const QString& digits, int pos, QSet<QString>& result);
};

#endif // NINEKEYBOARD_H
