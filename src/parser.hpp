#pragma once
#include "tokenization.hpp"

namespace node
{
struct Expr
{
    Token int_lit;
};

struct Exit
{
    Expr expr;
};
} // namespace node

using namespace node;

class Parser
{
  public:
    inline explicit Parser(std::vector<Token> tokens) : m_tokens(std::move(tokens))
    {
    }

    std::optional<Expr> parseExpr()
    {
        if (peek().has_value() && peek().value().type == TokenType::int_lit)
        {
            return Expr{.int_lit = consume()};
        }
        return {};
    }

    std::optional<Exit> parse()
    {
        std::optional<Exit> exitNode;
        while (peek().has_value())
        {
            if (peek().value().type == TokenType::_exit)
            {
                consume();
                if (auto node_expr = parseExpr())
                {
                    exitNode = Exit{.expr = node_expr.value()};
                }
                else
                {
                    std::cerr << "Expected expression doofus after exit statement" << std::endl;
                    exit(EXIT_FAILURE);
                }
                if (peek().has_value() && peek().value().type == TokenType::semi)
                {
                    consume();
                }
                else
                {
                    std::cerr << "Expected ';' doofus after exit statement" << std::endl;
                    exit(EXIT_FAILURE);
                }
            }
        }

        return exitNode;
    }

  private:
    std::vector<Token> m_tokens;

    [[nodiscard]] inline std::optional<Token> peek(int ahead = 0) const
    {
        if (m_index + ahead >= m_tokens.size())
        {
            return {};
        }
        return m_tokens.at(m_index + ahead);
    }

    [[nodiscard]] inline Token consume()
    {
        return m_tokens.at(m_index++);
    }

    size_t m_index = 0;
};