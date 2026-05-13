import nltk
import random

# 下载nltk中的words数据
nltk.download('words')

# 获取所有英文单词
words = nltk.corpus.words.words()

# 随机选择10000个单词（可能会有重复）
random_words = random.choices(words, k=100000)

# 保存到指定路径的dictionary2.txt文件
file_path = r'C:\Users\DJW\Desktop\3_Nine_Keys\dictionary2.txt'

with open(file_path, 'w') as file:
    for word in random_words:
        # 生成一个随机次数 (例如从1到1000)
        count = random.randint(1, 9999) 
        file.write(f"{word} {count}\n")
