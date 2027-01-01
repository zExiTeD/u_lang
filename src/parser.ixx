export module parser;

import std;
import token;
import lexer;

namespace lexer {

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

  struct binary_expression {
    expression_t* left;
    expression_t* right;
    token::token_kind_t op;
  };

  struct unary_expression {
    token::token_kind_t op;
    expression_t* operand;
  };

  union expression_t {};
  union statement_t  {};

  
  struct lexer_t {};


}
