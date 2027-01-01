export module lexer;

import std;
import token;

namespace lexer {

  export struct scanner_t {
    public:
      std::string_view            m_source_file;
      std::uint32_t               m_position;
      std::uint8_t                m_current_char;
      std::vector<token::token_t> m_tokens;

      scanner_t ( std::string_view source_file )
        : m_source_file(source_file), m_position(0)
      {
        m_current_char = m_source_file[ m_position ];
      }

      void tokenize_source_file() {
        auto insert_token =
          [this]( token::token_kind_t token_kind, std::string_view data ) {
            token::token_t token { token_kind, data };
            m_tokens.push_back(token);
          };

        while( !has_reached_end_of_source() ) {
          switch( m_current_char ) {
            case '+' : { insert_token( token::token_kind_t::plus         , m_source_file.substr( m_position, 1) ); } break;
            case '-' : { insert_token( token::token_kind_t::minus        , m_source_file.substr( m_position, 1) ); } break;
            case '*' : { insert_token( token::token_kind_t::asterisk     , m_source_file.substr( m_position, 1) ); } break;
            case '/' : { insert_token( token::token_kind_t::slash        , m_source_file.substr( m_position, 1) ); } break;
            case '%' : { insert_token( token::token_kind_t::percent      , m_source_file.substr( m_position, 1) ); } break;
            case '?' : { insert_token( token::token_kind_t::question_mark, m_source_file.substr( m_position, 1) ); } break;
            case ',' : { insert_token( token::token_kind_t::comma        , m_source_file.substr( m_position, 1) ); } break;
            case ':' : { insert_token( token::token_kind_t::colon        , m_source_file.substr( m_position, 1) ); } break;
            case ';' : { insert_token( token::token_kind_t::semi_colon   , m_source_file.substr( m_position, 1) ); } break;
            case '(' : { insert_token( token::token_kind_t::open_paren   , m_source_file.substr( m_position, 1) ); } break;
            case ')' : { insert_token( token::token_kind_t::close_paren  , m_source_file.substr( m_position, 1) ); } break;
            case '{' : { insert_token( token::token_kind_t::open_curly   , m_source_file.substr( m_position, 1) ); } break;
            case '}' : { insert_token( token::token_kind_t::close_curly  , m_source_file.substr( m_position, 1) ); } break;
            case '[' : { insert_token( token::token_kind_t::open_bracket , m_source_file.substr( m_position, 1) ); } break;
            case ']' : { insert_token( token::token_kind_t::close_bracket, m_source_file.substr( m_position, 1) ); } break;
            case '>' : {
                         if( read_next_source_byte() == '=' ) {
                           insert_token( token::token_kind_t::greater_than_equal_to, m_source_file.substr( m_position, 2) ); 
                           increment_source_position();
                         } else {
                           insert_token( token::token_kind_t::greater_than, m_source_file.substr( m_position, 1) ); 
                         }
                       } break;
            case '<' : {
                         if( read_next_source_byte() == '=' ) {
                           insert_token( token::token_kind_t::less_than_equal_to, m_source_file.substr( m_position, 2) ); 
                           increment_source_position();
                         } else {
                           insert_token( token::token_kind_t::less_than, m_source_file.substr( m_position, 1) ); 
                         }
                       } break;
            case '=' : {
                         if( read_next_source_byte() == '=' ) {
                           insert_token( token::token_kind_t::equality, m_source_file.substr( m_position, 2) ); 
                           increment_source_position();
                         } else {
                           insert_token( token::token_kind_t::equal, m_source_file.substr( m_position, 1) ); 
                         }
                       } break;
            case '\"': {
                         std::string_view token_data = scan_string_literal();
                         insert_token( token::token_kind_t::string_literal, token_data);
                       } break;
            case '\'': {
                         std::string_view token_data = scan_char_literal();
                         insert_token( token::token_kind_t::string_literal, token_data);
                       } break;
            default  : {
                         if( std::isalpha(m_current_char) || m_current_char == '_' ) {
                           std::string_view token_data = scan_identifier();
                           token::token_kind_t token_kind = token::is_identifier_a_keyword( token_data );

                           if(  token_kind == token::token_kind_t::invalid ) {
                             insert_token( token::token_kind_t::identifier, token_data);
                           } else {
                             insert_token( token_kind, token_data);
                           }
                           break;
                         }

                         if( std::isdigit( m_current_char ) ) {
                           token::token_kind_t token_kind = token::token_kind_t::invalid;
                           std::string_view token_data = scan_numeric_literal( &token_kind );
                           insert_token( token_kind, token_data);
                         }

                       }break;
          }
          increment_source_position();
        }

      }

    private:

      bool has_reached_end_of_source()    {
        if( m_position < m_source_file.length() ) {
          return false;
        } else {
          return true;
        }
      }

      void increment_source_position() {
          if( has_reached_end_of_source() ) {
              return;
          }
      
          m_position += 1;
      
          if( !has_reached_end_of_source() ) {
              m_current_char = m_source_file[m_position];
          }
      }

      char read_next_source_byte() {
          if( m_position + 1 >= m_source_file.length() ) {
              return '\0';
          }
      
          return m_source_file[m_position + 1];
      }

      void skip_consecutive_whitespace() {
        while( std::isspace(m_current_char) && ( !has_reached_end_of_source() ) ) {
          increment_source_position();
        }
      }

      std::string_view scan_string_literal() {
        increment_source_position();
        std::size_t start_position = m_position;

        while( !has_reached_end_of_source() ) {

          if( m_current_char == '"' ) {
            break;
          }

          if( m_current_char == '\\' ) {
            increment_source_position();
          }

          increment_source_position();
        }

        std::size_t length = m_position - start_position;
        increment_source_position();

        return m_source_file.substr(start_position, length);
      }

      std::string_view scan_char_literal() {
        increment_source_position();
        std::size_t start_position = m_position;

        if( m_current_char == '\\' ) {
          increment_source_position();
        }
        increment_source_position();

        std::size_t length = m_position - start_position;

        increment_source_position();

        return m_source_file.substr(start_position, length);
      }

      std::string_view scan_identifier() {
        std::size_t start_position = m_position;

        while( !has_reached_end_of_source() ) {

          if( m_current_char == '_' || std::isalpha( m_current_char) || std::isdigit( m_current_char) ) {
            increment_source_position();
            continue;
          } 

          break;
        }

        std::size_t length = m_position - start_position;
        return m_source_file.substr(start_position, length);

      }

      std::string_view scan_numeric_literal( token::token_kind_t* kind ) {
        std::size_t start_position = m_position;

        bool float_literal = false;

        while( !has_reached_end_of_source() ) {

          if( m_current_char == '.' ) {
            float_literal = true;
          }

          if( m_current_char == '_' || m_current_char == '.' || std::isdigit( m_current_char) ) {
            increment_source_position();
            continue;
          } 

          break;
        }

        if( float_literal )  { *kind = token::token_kind_t::float_literal; } 
        else { *kind = token::token_kind_t::number_literal; }


        std::size_t length = m_position - start_position;
        return m_source_file.substr(start_position, length);

      }

      void skip_source_comment() {}

  };

};
