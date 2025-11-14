#include <iostream>
#include <string>
#include <cctype>

std::string prepare_text(const std::string& text) {
    std::string clean;
    for (char c : text) {
        if (std::isalpha(c)) {
            clean += std::toupper(c);
        }
    }
    return clean;
}

std::string prepare_key(const std::string& key, size_t length) {
    std::string clean_key;
    for (char c : key) {
        if (std::isalpha(c)) {
            clean_key += std::toupper(c);
        }
    }
    std::string extended;
    for (size_t i = 0; i < length; ++i) {
        extended += clean_key[i % clean_key.size()];
    }
    return extended;
}

std::string vigenere(const std::string& text, const std::string& key, bool encrypt = true) {
    std::string clean_text = prepare_text(text);
    std::string ext_key = prepare_key(key, clean_text.size());
    std::string result;
    
    for (size_t i = 0; i < clean_text.size(); ++i) {
        char c = clean_text[i];
        char k = ext_key[i];
        char shifted = encrypt ?
            ((c - 'A' + k - 'A') % 26) + 'A' :
            ((c - 'A' - (k - 'A') + 26) % 26) + 'A';
        result += shifted;
    }
    return result;
}

int main() {
    std::cout << "Шифр Виженера\n";
    std::string text, key;
    char mode;

    std::cout << "Текст: ";
    std::getline(std::cin, text);
    std::cout << "Ключ: ";
    std::getline(std::cin, key);
    std::cout << "Режим (e — шифровать, d — расшифровать): ";
    std::cin >> mode;

    if (prepare_key(key, 1).empty()) {
        std::cout << "Ошибка: ключ должен содержать буквы.\n";
        return 1;
    }

    bool encrypt = (mode == 'e' || mode == 'E');
    std::string result = vigenere(text, key, encrypt);
    
    std::cout << (encrypt ? "Зашифровано" : "Расшифровано") << ": " << result << "\n";

    return 0;
}
