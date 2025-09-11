#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>
#include <array>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

/// This struct stores the options passed in via CLI.
struct RunningOptions {
  std::array<bool, 8> arr{1,0,0,0,0,0,0,0};
  
  size_t pass_length{ default_pass_length };  //!< Password length.
  bool show_password_strength{ false };
  bool use_lower {true};
  bool use_upper {false};
  bool use_digits {false};
  bool use_logograms {false};
  bool use_quotes {false};
  bool use_slashes {false};
  bool use_math {false};
  bool use_braces {false};
  bool verbose{false};
  bool help{false};
};

/// Show help screen and error message
void usage(std::string_view msg = "") {}

/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  std::cout << argv[0] << "\n";
  //
}

std::string generate_password(const RunningOptions& run_options) {
  int i = 0;
  while(i != run_options.pass_length)
    for(const char &p : run_options.arr){
      
      if(p){
      }
    }
  std::string password;

  

  return password;
}

std::string password_quality(std::string_view password) {
  // TODO Add your code here
  return "Weak";
}

int main(int argc, char* argv[]) {
  RunningOptions run_options;  // Stores incoming arguments.

  // (1) Validate command line arguments.
  std::cout << "Welcome to passgen v 1.0, © DIMAp 2025\n\n";
  validate_arguments(argc, argv, run_options);
  // (2) Generate password.
  auto password = generate_password(run_options);
  std::cout << ">>> The generated password is:\n" << password << "\n\n";
  // (3) Show password quality if requested.
  if (run_options.show_password_strength) {
    std::cout << ">>> Password strength: " << password_quality(password) << "\n\n";
  }

  return EXIT_SUCCESS;
}
