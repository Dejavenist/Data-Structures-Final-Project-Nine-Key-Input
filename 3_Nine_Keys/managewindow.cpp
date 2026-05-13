#include "managewindow.h"
#include "ui_managewindow.h"
#include <QStringList>
#include <QMessageBox>

ManageWindow::ManageWindow(TrieManager* manager, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ManageWindow),
    trieManager(manager)
{
    ui->setupUi(this);
    connect(ui->btnSubmit, &QPushButton::clicked, this, &ManageWindow::onSubmitClicked);

}

ManageWindow::~ManageWindow()
{
    delete ui;
}

void ManageWindow::appendOutput(const QString& text)
{
    ui->outputArea->append(text);
}

void ManageWindow::onSubmitClicked()
{
    QString word = ui->wordInput->text();
    QString count = ui->countInput->text();
    QString input = word;
    
    // 如果需要输入次数的操作，则拼接输入
    if (ui->btnAdd->isChecked() || ui->btnModify->isChecked()) {
        input = word + " " + count;
    }
    
    if (ui->btnAdd->isChecked()) {
        handleAdd(input);
    } else if (ui->btnModify->isChecked()) {
        handleModify(input);
    } else if (ui->btnDelete->isChecked()) {
        handleDelete(input);
    } else if (ui->btnQuery->isChecked()) {
        handleQuery();
    } else if (ui->btnDigitQuery->isChecked()) {
        handleDigitQuery(input);
    } else if (ui->btnRegexQuery->isChecked()) {
        handleRegexQuery(input);
    } else if (ui->btnPrefixQuery->isChecked()) {
        handlePrefixQuery(input);
    } else if (ui->btnQueryAll->isChecked()) {
        handleQueryAll();
    }
    
    appendOutput("------------------------------");
    ui->wordInput->clear();
    ui->countInput->clear();
}

void ManageWindow::handleAdd(const QString& input)
{
    QStringList parts = input.split(" ", QString::SplitBehavior::SkipEmptyParts);
    if (parts.size() != 2) {
        appendOutput("添加失败，请输入：单词 次数");
        return;
    }
    
    QString word = parts[0];
    bool ok;
    int count = parts[1].toInt(&ok);
    
    if (!ok || count <= 0) {
        appendOutput("添加失败，请输入合法字符串对应次数");
        return;
    }

    // 检查是否包含非法字符
    for (const QChar& ch : word) {
        if (!ch.isLower()) {
            appendOutput("请重新输入合法字符串（仅包含英文字符）");
            return;
        }
    }
    
    if (trieManager->insert(word, count)) {
        appendOutput(word + "添加成功");
    } else {
        appendOutput(word + "存在，已输入次数为" + QString::number(trieManager->getCount(word)) + "次");
    }
}

void ManageWindow::handleModify(const QString& input)
{
    QStringList parts = input.split(" ", QString::SplitBehavior::SkipEmptyParts);
    if (parts.size() != 2) {
        appendOutput("修改失败，请输入：单词 次数");
        return;
    }
    
    QString word = parts[0];
    bool ok;
    int count = parts[1].toInt(&ok);
    
    if (!ok || count <= 0) {
        appendOutput("修改失败，请输入合法字符串对应次数");
        return;
    }

    // 检查是否包含非法字符
    for (const QChar& ch : word) {
        if (!ch.isLower()) {
            appendOutput("请重新输入合法字符串（仅包含英文字符）");
            return;
        }
    }
    
    if (trieManager->modify(word, count)) {
        appendOutput(word + "修改成功");
    } else {
        appendOutput("修改失败，" + word + "不存在");
    }
}

void ManageWindow::handleDelete(const QString& input)
{
    if (input.isEmpty()) {
        appendOutput("请输入要删除的单词");
        return;
    }
    
    // 检查是否包含非法字符
    for (const QChar& ch : input) {
        if (!ch.isLower()) {
            appendOutput("请重新输入合法字符串（仅包含英文字符）");
            return;
        }
    }
    
    if (trieManager->remove(input)) {
        appendOutput("删除" + input + "成功");
    } else {
        appendOutput(input + "不存在");
    }
}

void ManageWindow::handleQuery()
{
    QString result = trieManager->getMostFrequent();
    if (result == "no words") {
        appendOutput("字符串库为空");
    } else {
        QStringList parts = result.split(" ");
        appendOutput(parts[0] + ": " + parts[1]);
    }
}

void ManageWindow::handleDigitQuery(const QString& input)
{
    if (input.isEmpty()) {
        appendOutput("请输入数字序列");
        return;
    }
    
    // 检查输入是否都是2-9的数字
    bool valid = true;
    for (const QChar& ch : input) {
        if (!ch.isDigit() || ch == '0' || ch == '1') {
            valid = false;
            break;
        }
    }
    
    if (!valid) {
        appendOutput("请输入合法的九键（2-9）数字序列");
        return;
    }
    
    QStringList results = trieManager->searchByDigits(input);
    if (results.isEmpty()) {
        appendOutput("no word");
    } else {
        for (const QString& word : results) {
            appendOutput(word);
        }
    }
}

void ManageWindow::handleRegexQuery(const QString& input)
{
    if (input.isEmpty()) {
        appendOutput("请输入正则表达式");
        return;
    }

    for (const QChar& ch : input) {
           if (!(ch.isLower() || ch == '?' || ch == '*')) {
               appendOutput("仅支持小写字母以及 ? 和 * 操作符");
               return;
           }
       }
    
    QStringList results = trieManager->searchByPattern(input);
    if (results.isEmpty()) {
        appendOutput("no word");
    } else {
        for (const QString& word : results) {
            appendOutput(word);
        }
    }
}

void ManageWindow::handlePrefixQuery(const QString& input)
{
    if (input.isEmpty()) {
        appendOutput("请输入前缀");
        return;
    }
    
    QStringList results = trieManager->searchByPrefix(input);
    if (results.isEmpty()) {
        appendOutput("查询失败，不存在匹配目标结果");
    } else {
        for (const QString& result : results) {
            QStringList parts = result.split(" ");
            if (parts.size() == 2) {
                appendOutput(parts[0] + ": " + parts[1]);
            }
        }
    }
}

void ManageWindow::handleQueryAll()
{
    QStringList results = trieManager->getAllWords();
    if (results.isEmpty()) {
        appendOutput("字符串库为空");
    } else {
        for (const QString& word : results) {
            QStringList parts = word.split(" ");
            if (parts.size() == 2) {
                appendOutput(parts[0] + ": " + parts[1]);
            }
        }
    }
} 
