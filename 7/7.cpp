#include <iostream>
#include <string>
#include <Windows.h> 


char toLowerChar(char c) 
{
    if (c >= 'A' && c <= 'Z') 
    {
        return c + ('a' - 'A');
    }
    return c;
}


char toUpperChar(char c) 
{
    if (c >= 'a' && c <= 'z') 
    {
        return c - ('a' - 'A');
    }
    return c;
}


void splitString(const std::string& str, std::string words[], int& count, int maxWords) 
{
    count = 0;
    int length = str.length();
    int start = 0, end = 0;

    while (end <= length && count < maxWords) 
    {
        if (end == length || str[end] == ' ') 
        {
            if (end > start) {
                std::string word;
                for (int i = start; i < end; ++i) 
                {
                    word += str[i];
                }
                words[count++] = word;
            }
            start = end + 1;
        }
        ++end;
    }
}


void formatWords(std::string words[], int count) 
{
    for (int i = 0; i < count; ++i) 
    {
        if (!words[i].empty()) 
        {
            
            words[i][0] = toUpperChar(words[i][0]);
            
            for (size_t j = 1; j < words[i].length(); ++j) 
            {
                words[i][j] = toLowerChar(words[i][j]);
            }
        }
    }
}


std::string joinWords(std::string words[], int count) 
{
    std::string result;
    for (int i = 0; i < count; ++i) 
    {
        if (i > 0) result += ' ';
        result += words[i];
    }
    return result;
}


bool isEmpty(const std::string& s) 
{
    return s.find_first_not_of(' ') == std::string::npos;
}


void ensurePeriod(std::string& s) 
{
    if (!s.empty() && s.back() != '.') 
    {
        s += '.';
    }
}


bool findWordIgnoreCase(const std::string& sentence, const std::string& word) 
{
    int lenSent = sentence.length();
    int lenWord = word.length();

    for (int i = 0; i <= lenSent - lenWord; ++i)
    {
        bool match = true;
        for (int j = 0; j < lenWord; ++j) 
        {
            if (toLowerChar(sentence[i + j]) != toLowerChar(word[j])) 
            {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int MAX_WORDS = 100;
    std::string inputLine;
    std::string words[MAX_WORDS];
    int wordCount;

    while (true) 
    {
        std::cout << "Введите предложение (или напишите 'выход' для завершения):\n";
        std::getline(std::cin, inputLine);

        
        std::string lowerInput;
        for (char c : inputLine) 
        {
            lowerInput += toLowerChar(c);
        }
        if (lowerInput == "выход" || lowerInput == "exit")
        {
            std::cout << "Завершение программы.\n";
            std::cout << "--------------------------------------------\n";
            Sleep(1500);
            break;
        }

        if (isEmpty(inputLine)) 
        {
            std::cout << "Пустая строка. Попробуйте еще раз.\n";
            continue;
        }

       
        splitString(inputLine, words, wordCount, MAX_WORDS);

       
        formatWords(words, wordCount);

        
        inputLine = joinWords(words, wordCount);

        
        ensurePeriod(inputLine);

        std::cout << "Обработанное предложение: " << inputLine << "\n";

        std::cout << "Введите слово для поиска:\n";
        std::string searchWord;
        std::getline(std::cin, searchWord);

        if (isEmpty(searchWord)) 
        {
            std::cout << "Пустое слово, пропускаем поиск.\n";
        }
        else 
        {
            if (findWordIgnoreCase(inputLine, searchWord)) 
            {
                std::cout << "Слово найдено.\n";
                Sleep(1550);
                system("cls");
            }
            else 
            {
                std::cout << "Слово не найдено.\n";
                Sleep(1550);
                system("cls");
            }
        }
    }
    return 0;
}