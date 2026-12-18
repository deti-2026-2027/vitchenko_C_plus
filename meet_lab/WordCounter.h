#ifndef WORDCOUNTER_H
#define WORDCOUNTER_H

#include <map>
#include <string>


class WordCounter {
public:
    bool ReadFileAndCountWords(const std::string& fileName);
    bool WriteCSV(const std::string& fileName);

private:
    std::map<std::string, int> words;
};

#endif
