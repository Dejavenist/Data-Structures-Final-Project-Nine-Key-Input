#ifndef TRIEMANAGER_H
#define TRIEMANAGER_H

#include <QString>
#include <QStringList>
#include <QMap>
#include <map>
#include <QFile>
#include <QTextStream>

class TrieManager {
private:
    struct TrieNode {
        TrieNode* children[26];
        int count;
        bool isEnd;
        
        TrieNode() : count(0), isEnd(false) {
            for(int i = 0; i < 26; i++) {
                children[i] = nullptr;
            }
        }
    };
    
    TrieNode* root;
    
public:
    static const QMap<QChar, QString> keypadMap;
    TrieManager();
    ~TrieManager();
    
    // 基本操作
    bool insert(const QString& word, int count);
    bool remove(const QString& word);
    bool modify(const QString& word, int count);
    
    // 查询操作
    QStringList searchByDigits(const QString& digits);
    QStringList searchByPattern(const QString& pattern);
    int getCount(const QString& word);
    QStringList searchByPrefix(const QString& prefix);
    QString getMostFrequent();
    QStringList getAllWords();
    void increaseWordFrequency(const QString& word);
    
    // 添加文件操作相关函数
    bool saveToFile(const QString& filename = "dictionary.txt");
    bool loadFromFile(const QString& filename = "dictionary.txt");
    
private:
    void deleteTree(TrieNode* node);
    bool isValidWord(const QString& word);
    bool isValidCount(int count);
    void searchByDigitsHelper(const QString& digits, int pos, QString& current, 
                            TrieNode* node, QStringList& result);
    void searchByPatternHelper(const QString& pattern, int pos, QString& current,
                             TrieNode* node, QStringList& result);
    void collectWords(TrieNode* node, QString& current, QStringList& result);
    void findMostFrequent(TrieNode* node, QString& current, 
                         QString& result, int& maxCount);
};

#endif // TRIEMANAGER_H
