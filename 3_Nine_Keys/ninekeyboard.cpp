#include "ninekeyboard.h"
#include "ui_ninekeyboard.h"
#include "managewindow.h"
#include <QListWidget>
#include <QDebug>

NineKeyBoard::NineKeyBoard(TrieManager* manager, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::NineKeyBoard),
    trieManager(manager),
    isNumberMode(false)
{
    ui->setupUi(this);
    // 连接数字按键信号
    connect(ui->btn0, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn1, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn2, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn3, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn4, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn5, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn6, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn7, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn8, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);
    connect(ui->btn9, &QPushButton::clicked, this, &NineKeyBoard::onNumberClicked);

    // 连接功能按键信号
    connect(ui->btnDelete, &QPushButton::clicked, this, &NineKeyBoard::onDeleteClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &NineKeyBoard::onClearClicked);
    connect(ui->btnSpace, &QPushButton::clicked, this, &NineKeyBoard::onSpaceClicked);
    connect(ui->btnEnter, &QPushButton::clicked, this, &NineKeyBoard::onEnterClicked);
    connect(ui->btnManage, &QPushButton::clicked, this, &NineKeyBoard::onManageClicked);
    connect(ui->btnSwitch, &QPushButton::clicked, this, &NineKeyBoard::onSwitchClicked);

    // 连接候选词列表点击信号
    connect(ui->suggestionList, &QListWidget::itemClicked, this, &NineKeyBoard::onSuggestionClicked);

    // 连接新按钮的信号
    connect(ui->btnPlus, &QPushButton::clicked, this, &NineKeyBoard::onPlusClicked);
    connect(ui->btnMinus, &QPushButton::clicked, this, &NineKeyBoard::onMinusClicked);
    connect(ui->btnStar, &QPushButton::clicked, this, &NineKeyBoard::onStarClicked);
    connect(ui->btnQuestion, &QPushButton::clicked, this, &NineKeyBoard::onQuestionClicked);
    ui->suggestionList->setStyleSheet(
        "QListWidget {"
        "   background-color: white;"
        "}"
        "QListWidget::item {"
        "   background-color: #F8F9FA;"
        "   color: #212529;"
        "   padding: 8px 16px;"
        "   margin: 2px;"
        "   min-width: 80px;"
        "}"
        "QListWidget::item:hover {"
        "   background-color: #E9ECEF;"
        "   border: 1px solid #339AF0;"
        "}"
        "QListWidget::item:selected {"
        "   background-color: #339AF0;"
        "   color: white;"
        "}"
    );
}

NineKeyBoard::~NineKeyBoard()
{
    delete ui;
}

void NineKeyBoard::onNumberClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    QChar digit = button->text()[0];
    if (digit.isDigit()) {
        if (isNumberMode) {
            ui->inputArea->insertPlainText(QString(digit));
        } else if (digit != '0' && digit != '1') {
            currentDigits += digit;
            ui->digitsLabel->setText(currentDigits);
            
            if (currentDigits.contains('*') || currentDigits.contains('?')) {
                updateRegexResults(currentDigits);
            } else {
                updateSuggestions();
            }
        }
    }
}

void NineKeyBoard::onDeleteClicked()
{
    if (!currentDigits.isEmpty()) {
        currentDigits.chop(1);
        ui->digitsLabel->setText(currentDigits);
        
        if (currentDigits.isEmpty()) {
            ui->suggestionList->clear();
        } else if (currentDigits.contains('*') || currentDigits.contains('?')) {
            updateRegexResults(currentDigits);
        } else {
            updateSuggestions();
        }
    } else {
        QTextCursor cursor = ui->inputArea->textCursor();
        cursor.deletePreviousChar();
    }
}

void NineKeyBoard::onClearClicked()
{
    currentDigits.clear();
    ui->digitsLabel->clear();
    ui->suggestionList->clear();
}

void NineKeyBoard::onSpaceClicked()
{
    ui->inputArea->insertPlainText(" ");
}

void NineKeyBoard::onEnterClicked()
{
    ui->inputArea->insertPlainText("\n");
}

void NineKeyBoard::onManageClicked()
{
    ManageWindow* manageWindow = new ManageWindow(trieManager);
    manageWindow->setAttribute(Qt::WA_DeleteOnClose);  // 关闭时自动删除
    manageWindow->show();
}

void NineKeyBoard::onSuggestionClicked(QListWidgetItem* item)
{
    if (item) {
        ui->inputArea->insertPlainText(item->text());
        trieManager->increaseWordFrequency(item->text());
        onClearClicked();
    }
}

void NineKeyBoard::onSwitchClicked()
{
    isNumberMode = !isNumberMode;
    updateButtonText();
}

void NineKeyBoard::updateButtonText()
{
    // 更新按钮显示的文本
    if (isNumberMode) {
        ui->btn1->setText("1");
        ui->btn2->setText("2");
        ui->btn3->setText("3");
        ui->btn4->setText("4");
        ui->btn5->setText("5");
        ui->btn6->setText("6");
        ui->btn7->setText("7");
        ui->btn8->setText("8");
        ui->btn9->setText("9");
        ui->btn0->setText("0");
        ui->btnSwitch->setText("ABC");
    } else {
        ui->btn1->setText("1");
        ui->btn2->setText("2\nabc");
        ui->btn3->setText("3\ndef");
        ui->btn4->setText("4\nghi");
        ui->btn5->setText("5\njkl");
        ui->btn6->setText("6\nmno");
        ui->btn7->setText("7\npqrs");
        ui->btn8->setText("8\ntuv");
        ui->btn9->setText("9\nwxyz");
        ui->btn0->setText("0");
        ui->btnSwitch->setText("123");
    }
}

void NineKeyBoard::updateSuggestions()
{
    ui->suggestionList->clear();
    if (currentDigits.isEmpty()) return;
    
    // 存储所有可能的字母组合
    QSet<QString> combinations;
    generateCombinations("", currentDigits, 0, combinations);
    
    // 存储匹配的单词及其词频
    QMap<QString, int> matchedWords;
    for (const QString& combination : combinations) {
        QStringList words = trieManager->searchByPrefix(combination);
        for (const QString& wordWithCount : words) {
            QStringList parts = wordWithCount.split(" ");
            if (parts.size() == 2) {
                matchedWords[parts[0]] = parts[1].toInt();
            }
        }
    }
    
    // 按词频排序
    QList<QPair<QString, int>> sortedWords;
    for (auto it = matchedWords.begin(); it != matchedWords.end(); ++it) {
        sortedWords.append(qMakePair(it.key(), it.value()));
    }
    
    std::sort(sortedWords.begin(), sortedWords.end(), 
        [](const QPair<QString, int>& a, const QPair<QString, int>& b) {
            return a.second > b.second;
    });

    // 添加数字提示
    ui->digitsLabel->setText(currentDigits + " | " + QString::number(sortedWords.size()) + "个候选词");
    
    // 添加匹配的单词到候选列表
    for (const auto& pair : sortedWords) {
        QListWidgetItem* item = new QListWidgetItem(pair.first);
        item->setTextAlignment(Qt::AlignCenter);
        ui->suggestionList->addItem(item);
    }
    
    // 显示当前按键对应的所有字母
    QString letters = trieManager->keypadMap[currentDigits.back()];
    for (const QChar& letter : letters) {
        QListWidgetItem* item = new QListWidgetItem(QString(letter));
        item->setTextAlignment(Qt::AlignCenter);
        ui->suggestionList->addItem(item);
    }
}

void NineKeyBoard::generateCombinations(const QString& current, const QString& digits, int pos, QSet<QString>& result)
{
    if (pos == digits.length()) {
        result.insert(current);
        return;
    }
    
    QChar digit = digits[pos];
    QString letters = trieManager->keypadMap[digit];
    
    for (const QChar& letter : letters) {
        generateCombinations(current + letter, digits, pos + 1, result);
    }
}

void NineKeyBoard::onPlusClicked()
{
    ui->inputArea->insertPlainText("+");
}

void NineKeyBoard::onMinusClicked()
{
    ui->inputArea->insertPlainText("-");
}

void NineKeyBoard::onStarClicked()
{
    currentDigits += "*";
    ui->digitsLabel->setText(currentDigits);
    updateRegexResults(currentDigits);
}

void NineKeyBoard::onQuestionClicked()
{
    currentDigits += "?";
    ui->digitsLabel->setText(currentDigits);
    updateRegexResults(currentDigits);
}

// 添加一个新的辅助函数用于生成正则模式
void NineKeyBoard::generatePatterns(const QString& input, QStringList& patterns) {
    // 如果没有数字，直接添加当前模式
    if (!input.contains(QRegExp("[2-9]"))) {
        patterns.append(input);
        return;
    }
    
    // 找到第一个数字
    for (int i = 0; i < input.length(); i++) {
        if (input[i].isDigit() && input[i] != '0' && input[i] != '1') {
            QString letters = trieManager->keypadMap[input[i]];
            for (const QChar& letter : letters) {
                QString newPattern = input;
                newPattern.replace(i, 1, letter);
                generatePatterns(newPattern, patterns);
            }
            return;
        }
    }
}

void NineKeyBoard::updateRegexResults(const QString& input) {
    QStringList patterns;
    generatePatterns(input, patterns);
    
    QSet<QString> results;
    for (const QString& pattern : patterns) {
        QStringList matches = trieManager->searchByPattern(pattern);
        results.unite(QSet<QString>::fromList(matches));
    }

    ui->suggestionList->clear();
    ui->digitsLabel->setText(currentDigits + " | " + QString::number(results.size()) + "个候选词");
    
    for (const QString& word : results) {
        QListWidgetItem* item = new QListWidgetItem(word);
        item->setTextAlignment(Qt::AlignCenter);
        ui->suggestionList->addItem(item);
    }
}
