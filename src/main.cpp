#include <iostream>
#include <fstream>
#include <sstream>
#include <optional>
#include <string>
#include <vector>

enum class TokenType
{
    _return,
    int_lit,
    semi
};

struct Token
{
    TokenType type;
    std::optional<std::string> value;
};

std::vector<Token> tokenize(const std::string &source)
{
    std::string buff;
    std::vector<Token> tokens;
    for (int i = 0; i < source.size(); i++)
    {
        char ch = source.at(i);
        if (std::isalpha(ch))
        {
            buff.push_back(ch);
            i++;
            while (std::isalnum(source.at(i)))
            {
                buff.push_back(source.at(i));
                i++;
            }
            i--;

            if (buff == "return")
            {
                tokens.push_back(Token{TokenType::_return, std::nullopt});
                buff.clear();
                continue;
            }
            else
            {
                std::cerr << "Unknown identifier MF : " << buff << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        else if (std::isdigit(ch))
        {
            buff.push_back(ch);
            i++;
            while (std::isdigit(source.at(i)))
            {
                buff.push_back(source.at(i));
                i++;
            }
            i--;

            tokens.push_back(Token{TokenType::int_lit, buff});
            buff.clear();
            continue;
        }
        else if (ch == ';')
        {
            tokens.push_back(Token{TokenType::semi, std::nullopt});
        }
        else if (std::isspace(ch))
        {
            continue;
        }
        else
        {
            std::cerr << "Unknown character MF : " << ch << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    return tokens;
}

std::string tokensToASM(const std::vector<Token> &tokens)
{
    std::stringstream asmCode;
    asmCode << "global _start\n_start:\n";
    for (int i = 0; i < tokens.size(); i++)
    {
        const Token &token = tokens.at(i);
        if (token.type == TokenType::_return)
            if (i + 1 < tokens.size() && tokens.at(i + 1).type == TokenType::int_lit)
                if (i + 2 < tokens.size() && tokens.at(i + 2).type == TokenType::semi)
                {
                    asmCode << "    mov rax, 60\n";
                    asmCode << "    mov rdi, " << tokens.at(i + 1).value.value() << "\n";
                    asmCode << "    syscall\n";
                }
    }
    return asmCode.str();
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Incorrect usage. Correct usage:" << std::endl;
        std::cerr << "hydro <input.hy>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string contents;

    {
        std::fstream input(argv[1], std::ios::in);
        std::stringstream buffer;
        buffer << input.rdbuf();
        contents = buffer.str();
    }

    std::cout << "Tokenizing..." << std::endl;
    std::vector<Token> tokens = tokenize(contents);
    std::cout << "Generating assembly..." << std::endl;
    std::string asmCode = tokensToASM(tokens);
    std::cout << "Outputting assembly to output.asm..." << std::endl;
    {
        std::ofstream output("output.asm", std::ios::out);
        output << asmCode;
    }

    system("nasm -f elf64 output.asm -o output.o");
    system("ld -o output output.o");

    return EXIT_SUCCESS;
}