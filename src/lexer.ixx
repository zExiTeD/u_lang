export module lexer;

import std;
import token;

export struct scanner_t {
  public:
    std::string_view            m_source_file;
    std::vector<token::token_t> m_tokens;
    std::uint32_t               m_position;
    std::uint8_t                m_current_char;

    scanner_t ( std::string_view source_file )
    : m_source_file(source_file)
    {}

    void tokenize_source_file() {
      auto insert_unit_token =
        [this]( token::token_kind_t token_kind, std::string_view data ) {
          token::token_t token { token_kind, data };
          m_tokens.push_back(token);
        };

      while( !has_reached_end_of_source() ) {
        switch( m_current_char ) {
          case '+': { insert_unit_token( token::token_kind_t::plus, m_source_file.substr( m_position, 1) ); } break;
          case '-':
          default:
                    break;
        }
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
            } else {
                m_position += 1;
                m_current_char = m_source_file[ m_position ];
            }
        }

        char read_next_source_byte() {
            if( has_reached_end_of_source() ) {
                return '\0';
            } else {
                return m_source_file[ m_position + 1];
            }
        }

        void skip_consecutive_whitespace() {
            while( std::isspace(m_current_char) && ( !has_reached_end_of_source() ) ) {
              increment_source_position();
            }
        }

        void scan_identifier() {}

        void scan_numeric_literal() {}

        void scan_string_literal() {}

        void skip_source_comment() {}

};
