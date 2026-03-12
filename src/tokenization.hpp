#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

enum class TokenType
{
    _exit,
    int_lit,
    semi
};

struct Token
{
    TokenType type;
    std::optional<std::string> value;
};

class Tokenizer
{
  public:
    inline explicit Tokenizer(std::string src) : m_src(std::move(src))
    {
    }

    inline std::vector<Token> tokenize()
    {
        std::string buff;
        std::vector<Token> tokens;

        while (peek().has_value())
        {
            if (std::isalpha(peek().value()))
            {
                buff.push_back(consume());

                while (peek().has_value() && std::isalnum(peek().value()))
                {
                    buff.push_back(consume());
                }

                if (buff == "exit")
                {
                    tokens.push_back(Token{TokenType::_exit, std::nullopt});
                    buff.clear();
                    continue;
                }

                else
                {
                    std::cerr << "Unknown identifier mother fucker : " << buff << std::endl;
                    exit(EXIT_FAILURE);
                }
            }

            else if (std::isdigit(peek().value()))
            {
                buff.push_back(consume());

                while (peek().has_value() && std::isdigit(peek().value()))
                {
                    buff.push_back(consume());
                }

                tokens.push_back(Token{TokenType::int_lit, buff});
                buff.clear();
                continue;
            }

            else if (peek().value() == ';')
            {
                consume();
                tokens.push_back(Token{TokenType::semi, std::nullopt});
                continue;
            }

            else if (std::isspace(peek().value()))
            {
                consume();
                continue;
            }

            else
            {
                std::cerr << "Unknown character mother fucker : " << peek().value() << std::endl;
                exit(EXIT_FAILURE);
            }
        }

        m_index = 0;

        return tokens;
    }

  private:
    [[nodiscard]] inline std::optional<char> peek(int ahead = 0) const
    {
        if (m_index + ahead >= m_src.size())
        {
            return {};
        }
        return m_src.at(m_index + ahead);
    }

    [[nodiscard]] inline char consume()
    {
        return m_src.at(m_index++);
    }

    const std::string m_src;

    size_t m_index = 0;
};