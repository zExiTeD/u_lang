import std;

import lexer;

int main() {
  std::string source_file = R"( raw string -+*/% "helloworld" 10_2 10.2 )";
  auto scanner = lexer::scanner_t( source_file );

  scanner.tokenize_source_file();

  for( auto& tkn : scanner.m_tokens ) {

    std::println("token_data : {}", tkn.m_data);
  }
}
