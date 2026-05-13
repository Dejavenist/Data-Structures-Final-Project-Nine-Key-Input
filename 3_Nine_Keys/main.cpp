#include <QApplication>
#include "ninekeyboard.h"
#include "triemanager.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // 创建共享的 TrieManager
    TrieManager* trieManager = new TrieManager();
    
    // 加载词典文件
    trieManager->loadFromFile("C:\\Users\\DJW\\Desktop\\3_Nine_Keys\\dictionary.txt");
    
    // 创建并显示九键输入界面
    NineKeyBoard w(trieManager);
    w.show();
    
    int result = a.exec();

    // 保存词典文件
    trieManager->saveToFile("C:\\Users\\DJW\\Desktop\\3_Nine_Keys\\dictionary.txt");
    
    delete trieManager;
    return result;
}
