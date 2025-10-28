#pragma once

#include <iostream>
#include <memory>
#include <vector>

#include "CommandHandler.hpp"
#include "Parser.hpp"

class Console
{
public:
    void addHandler(std::unique_ptr<CommandHandler> handler)
    {
        handlers.push_back(std::move(handler));
    }

    void printHandlers() const {
        for (const auto& handler : handlers)
        {
            std::cout << '\t' << handler->getCommandName() << "\n";
        }
    }

    [[noreturn]] void run()
    {
        std::string line;
        std::cout << "Welcome\nPossible commands:\n";
        printHandlers();
        while (true)
        {
            std::cout << ">";
            getline(std::cin, line);
            const auto data = parser.parse(line);
            if (!handle(data))
                std::cout << "*** Unknown command! ***" << std::endl;
        }
    }

private:
    bool handle(const Parser::Data& data) const {
        for (const auto& handler : handlers)
        {
            if (handler->getCommandName() == data.command)
            {
                handler->handle(data.parameters);
                return true;
            }
        }
        return false;
    }

    Parser parser;
    std::vector<std::unique_ptr<CommandHandler>> handlers;
};