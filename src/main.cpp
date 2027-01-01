import std;

import lexer;

int main() {
  std::string source_file =
    R"( raw string -+*/% "helloworld" 'h' '\'' " \"sigma\" " 10_2 10.2 module )";
  auto scanner = lexer::scanner_t( source_file );

  scanner.tokenize_source_file();

  for( auto& tkn : scanner.m_tokens ) {
    std::println("token_kind: {:<18} ,token_data : {}", tkn.to_string(), tkn.m_data);
  }

}
