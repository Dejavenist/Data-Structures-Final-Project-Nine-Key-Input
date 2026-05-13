#include "triemanager.h"
#include <QMap>
#include <QFile>
#include <QTextStream>

TrieManager::TrieManager() {
    root = new TrieNode();
}

TrieManager::~TrieManager() {
    deleteTree(root);
}

void TrieManager::deleteTree(TrieNode* node) {
    if (!node) return;
    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            deleteTree(node->children[i]);
        }
    }
    delete node;
}

bool TrieManager::isValidWord(const QString& word) {
    for (const QChar& ch : word) {
        if (!ch.isLower()) return false;
    }
    return !word.isEmpty();
}

bool TrieManager::isValidCount(int count) {
    return count > 0;
}

bool TrieManager::insert(const QString& word, int count) {
    if (!isValidWord(word) || !isValidCount(count)) {
        return false;
    }

    TrieNode* current = root;
    for (const QChar& ch : word) {
        int index = ch.toLatin1() - 'a';
        if (!current->children[index]) {
            current->children[index] = new TrieNode();
        }
        current = current->children[index];
    }

    if (current->isEnd) {
        return false;
    }

    current->isEnd = true;
    current->count = count;
    return true;
}

bool TrieManager::remove(const QString& word) {
    if (!isValidWord(word)) {
        return false;
    }

    TrieNode* current = root;
    for (const QChar& ch : word) {
        int index = ch.toLatin1() - 'a';
        if (!current->children[index]) {
            return false; // 单词不存在
        }
        current = current->children[index];
    }

    if (!current->isEnd) {
        return false; // 单词不存在
    }

    current->isEnd = false;
    current->count = 0;
    return true;
}

bool TrieManager::modify(const QString& word, int count) {
    if (!isValidWord(word) || !isValidCount(count)) {
        return false;
    }

    TrieNode* current = root;
    for (const QChar& ch : word) {
        int index = ch.toLatin1() - 'a';
        if (!current->children[index]) {
            return insert(word, count);
        }
        current = current->children[index];
    }

    if (!current->isEnd) {
        return insert(word, count); // 如果不存在，则插入
    }

    current->count = count;
    return true;
}

const QMap<QChar, QString> TrieManager::keypadMap {
    {'2', "abc"}, {'3', "def"}, {'4', "ghi"}, {'5', "jkl"},
    {'6', "mno"}, {'7', "pqrs"}, {'8', "tuv"}, {'9', "wxyz"}
};

QStringList TrieManager::searchByDigits(const QString& digits) {
    QStringList result;
    if (digits.isEmpty()) return result;

    // 检查输入的合法性
    for (const QChar& digit : digits) {
        if (!keypadMap.contains(digit)) {
            return result;
        }
    }

    QString current;
    searchByDigitsHelper(digits, 0, current, root, result);

    // 按照输入次数排序，次数相同按字母顺序
    std::sort(result.begin(), result.end(), [this](const QString& a, const QString& b) {
        int countA = getCount(a);
        int countB = getCount(b);
        if (countA != countB) return countA > countB;
        return a < b;
    });

    return result;
}

void TrieManager::searchByDigitsHelper(const QString& digits, int pos, QString& current,
                                     TrieNode* node, QStringList& result) {
    if (!node) return;

    if (pos == digits.length()) {
        if (node->isEnd) {
            result.append(current);
        }
        return;
    }

    QString letters = keypadMap[digits[pos]];
    for (const QChar& letter : letters) {
        int index = letter.toLatin1() - 'a';
        if (node->children[index]) {
            current.append(letter);
            searchByDigitsHelper(digits, pos + 1, current, node->children[index], result);
            current.chop(1);
        }
    }
}

QStringList TrieManager::searchByPattern(const QString& pattern) {
    QStringList result;
    if (pattern.isEmpty()) return result;

    QString current;
    searchByPatternHelper(pattern, 0, current, root, result);
    return result;
}

void TrieManager::searchByPatternHelper(const QString& pattern, int pos, QString& current,
                                      TrieNode* node, QStringList& result) {
    if (!node) return;

    if (pos == pattern.length()) {
        if (node->isEnd) {
            result.append(current);
        }
        return;
    }

    if (pattern[pos] == '*') {
        // 匹配0个或多个字符
        searchByPatternHelper(pattern, pos + 1, current, node, result);
        for (int i = 0; i < 26; i++) {
            if (node->children[i]) {
                current.append(QChar('a' + i));
                searchByPatternHelper(pattern, pos, current, node->children[i], result);
                current.chop(1);
            }
        }
    } else if (pattern[pos] == '?') {
        // 匹配任意一个字符
        for (int i = 0; i < 26; i++) {
            if (node->children[i]) {
                current.append(QChar('a' + i));
                searchByPatternHelper(pattern, pos + 1, current, node->children[i], result);
                current.chop(1);
            }
        }
    } else {
        // 匹配具体字符
        int index = pattern[pos].toLatin1() - 'a';
        if (node->children[index]) {
            current.append(pattern[pos]);
            searchByPatternHelper(pattern, pos + 1, current, node->children[index], result);
            current.chop(1);
        }
    }
}

int TrieManager::getCount(const QString& word) {
    if (!isValidWord(word)) return 0;

    TrieNode* current = root;
    for (const QChar& ch : word) {
        int index = ch.toLatin1() - 'a';
        if (!current->children[index]) {
            return 0;
        }
        current = current->children[index];
    }

    return current->isEnd ? current->count : 0;
}

QStringList TrieManager::searchByPrefix(const QString& prefix) {
    QStringList result;
    if (!isValidWord(prefix)) return result;

    // 找到前缀对应的节点
    TrieNode* current = root;
    for (const QChar& ch : prefix) {
        int index = ch.toLatin1() - 'a';
        if (!current->children[index]) {
            return result;
        }
        current = current->children[index];
    }

    // 从该节点开始搜索所有单词
    QString current_word = prefix;
    collectWords(current, current_word, result);
    return result;
}

void TrieManager::collectWords(TrieNode* node, QString& current, QStringList& result) {
    if (!node) return;

    if (node->isEnd) {
        result.append(current + " " + QString::number(node->count));
    }

    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            current.append(QChar('a' + i));
            collectWords(node->children[i], current, result);
            current.chop(1);
        }
    }
}

QString TrieManager::getMostFrequent() {
    QString result;
    int maxCount = 0;
    QString current;
    findMostFrequent(root, current, result, maxCount);
    return result.isEmpty() ? "no words" : result + " " + QString::number(maxCount);
}

void TrieManager::findMostFrequent(TrieNode* node, QString& current,
                                 QString& result, int& maxCount) {
    if (!node) return;

    if (node->isEnd && node->count > maxCount) {
        maxCount = node->count;
        result = current;
    }

    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            current.append(QChar('a' + i));
            findMostFrequent(node->children[i], current, result, maxCount);
            current.chop(1);
        }
    }
}

QStringList TrieManager::getAllWords() {
    QStringList result;
    QString current;
    collectWords(root, current, result);
    return result;
}

bool TrieManager::saveToFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    QStringList words = getAllWords();
    for (const QString& wordWithCount : words) {
        out << wordWithCount << "\n";
    }

    file.close();
    return true;
}

bool TrieManager::loadFromFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(" ");
        if (parts.size() == 2) {
            bool ok;
            int count = parts[1].toInt(&ok);
            if (ok) {
                insert(parts[0], count);
            }
        }
    }

    file.close();
    return true;
}

void TrieManager::increaseWordFrequency(const QString& word) {
    TrieNode* node = root;
    for (const QChar& ch : word) {
        int index = ch.toLatin1() - 'a';
        if (!node->children[index]) {
            return;  // 单词不存在
        }
        node = node->children[index];
    }

    if (node && node->isEnd) {
        node->count++;  // 增加单词频率
    }
}
