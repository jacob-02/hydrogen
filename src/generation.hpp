#pragma once
#include "parser.hpp"

class Generator
{
  public:
    inline explicit Generator(Exit root) : m_root(std::move(root)){};

    [[nodiscard]] std::string generate() const
    {
        std::stringstream asmCode;
        asmCode << "global _start\n_start:\n";
        asmCode << "    mov rax, 60\n";
        asmCode << "    mov rdi, " << m_root.expr.int_lit.value.value() << "\n";
        asmCode << "    syscall\n";
        return asmCode.str();
    }

  private:
    const Exit m_root;
};