#include <filesystem>

#include "inc/Console.hpp"
#include "inc/Handlers.hpp"

int main(int argc, char* argv[]) {

  Console console;
  console.addHandler(std::make_unique<TaskRunner>());
  console.addHandler(std::make_unique<Quitter>());

  console.run();

  return 0;
}
