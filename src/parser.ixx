export module parser;

import std;
import token;
import lexer;

namespace parser {

  struct expression_t;
  struct statement_t ;

  enum class unary_operator_t : std::uint8_t {
    op_plus,
    op_minus,

    op_logical_not,
    op_bitwise_not,

    op_pointer_dereference,
    op_pointer_address_of,
  };

  enum class binary_operator_t : std::uint8_t {
    op_plus,
    op_minus,
    op_multiplication,
    op_division,
    op_modulo,

    op_equality,

    op_greater_than,
    op_greater_than_equal_to,
    op_less_than,
    op_less_than_equal_to,

    op_logical_and,
    op_logical_or,
    op_logical_xor,

    op_bitwise_and,
    op_bitwise_or,
    op_bitwise_xor,

    op_bitshift_left,
    op_bitshift_right,
  };


  struct binary_expression_t {
      expression_t* left;
      expression_t* right;
      binary_operator_t op;
  };
  
  struct unary_expression_t {
      unary_operator_t op;
      expression_t* operand;
  };
  
  struct integer_literal_t {
      std::int64_t value;
  };
  
  struct identifier_expression_t {
      std::string_view name;
  };

  struct function_call_expression_t {
      expression_t* callee;
      std::pmr::vector<expression_t*> arguments;
  };
  
  struct expression_t {
      std::variant<
          integer_literal_t,
          identifier_expression_t,
          function_call_expression_t,
          unary_expression_t,
          binary_expression_t
      > value;
  };

  struct statement_t  {};

struct parser_t {
    std::span<const token::token_t> m_tokens;
    std::pmr::vector<statement_t>   m_statements;
    std::size_t                     m_position = 0;

    parser_t(
        std::span<const token::token_t> tokens,
        std::pmr::memory_resource* memory_resource
    )
        : m_tokens(tokens),
          m_statements(memory_resource) {}


    void parse_program() {

      while( ! is_at_the_end() ) {
        parse_statement();
      }
      
    }
  private:
    bool is_at_the_end () {
      return m_position >= m_tokens.size();
    }

    token::token_t peek_current_token () {
      return m_tokens[ m_position ];
    }

    void advance () {
      m_position += 1;
    }

    void parse_statement() {
      auto itoken = peek_current_token();

      switch( itoken ) {
      }
    }

};


}
