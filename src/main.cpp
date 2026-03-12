#include "generation.hpp"
#include "parser.hpp"
#include "tokenization.hpp"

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

    Tokenizer tokenizer(std::move(contents));
    std::vector<Token> tokens = tokenizer.tokenize();

    Parser parser(std::move(tokens));
    std::optional<Exit> tree = parser.parse();

    if (!tree.has_value())
    {
        std::cerr << "Parsing failed bsdk" << std::endl;
        return EXIT_FAILURE;
    }

    Generator generator(tree.value());
    std::cout << "Generating assembly..." << std::endl;
    std::string asmCode = generator.generate();
    std::cout << "Outputting assembly to output.asm..." << std::endl;
    {
        std::ofstream output("output.asm", std::ios::out);
        output << asmCode;
    }

    system("nasm -f elf64 output.asm -o output.o");
    system("ld -o output output.o");

    return EXIT_SUCCESS;
}