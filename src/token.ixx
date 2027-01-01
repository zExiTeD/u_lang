export module token;

import std;

namespace token {

export enum class token_kind_t : std::uint8_t {
    string_literal = 20,
    char_literal,
    number_literal,
    float_literal,

    identifier,

    open_paren,
    close_paren,
    open_bracket,
    close_bracket,
    open_curly,
    close_curly,

    comma,
    colon,
    semi_colon,

    equal,
    ampersand,

    plus,
    minus,
    asterisk,
    slash,
    percent,
    question_mark,

    greater_than,
    less_than,

    greater_than_equal_to,
    less_than_equal_to,

    equality,

    keyword_fn = 0,
    keyword_if,
    keyword_else,
    keyword_while,
    keyword_for,
    keyword_match,
    keyword_case,
    keyword_let,
    keyword_var,
    keyword_true,
    keyword_false,
    keyword_and,
    keyword_or,
    keyword_not,
    keyword_xor,
    keyword_import,
    keyword_module,
    keyword_public,
    keyword_return,

    invalid,
};


constexpr std::string_view tokens [] = {
    "keyword_fn ",
    "keyword_if",
    "keyword_else",
    "keyword_while",
    "keyword_for",
    "keyword_match",
    "keyword_case",
    "keyword_let",
    "keyword_var",
    "keyword_true",
    "keyword_false",
    "keyword_and",
    "keyword_or",
    "keyword_not",
    "keyword_xor",
    "keyword_import",
    "keyword_module",
    "keyword_public",
    "keyword_return",

    "invalid",
    "string_literal",
    "char_literal",
    "number_literal",
    "float_literal",

    "identifier",

    "open_paren",
    "close_paren",
    "open_bracket",
    "close_bracket",
    "open_curly",
    "close_curly",

    "comma",
    "colon",
    "semi_colon",

    "equal",
    "ampersand",

    "plus",
    "minus",
    "asterisk",
    "slash",
    "percent",
    "question_mark",

    "greater_than",
    "less_than",

    "greater_than_equal_to",
    "less_than_equal_to",

    "equality",
};

constexpr std::string_view keywords [] = {
    "fn",
    "if",
    "else",
    "while",
    "for",
    "match",
    "case",
    "let",
    "var",
    "true",
    "false",
    "and",
    "or",
    "not",
    "xor",
    "import",
    "module",
    "public",
    "return",
};

export struct token_t {
    token_kind_t     m_kind = token_kind_t::invalid;
    std::string_view m_data;

    token_t( token_kind_t kind, std::string_view data )
        : m_kind(kind), m_data(data)
    {}

    std::string_view keyword_to_string() {
        std::string_view str = keywords[0];
        return str;
    }

    std::string_view to_string() {
        std::string_view str = tokens[ static_cast<std::uint8_t>(m_kind) ];
        return str;
    }
};

export token_kind_t is_identifier_a_keyword( std::string_view token_data ) {
  std::size_t index = -1;

  for( auto [i, val] : std::views::enumerate(keywords) ) {
    if( val == token_data ) {
      index = i;
    }
  }

  if( index != -1 ) {
    return static_cast<token_kind_t>( index );
  } else {
    return token_kind_t::invalid;
  }

}

}
