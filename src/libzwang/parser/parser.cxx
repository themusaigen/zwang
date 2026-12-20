/*
 * Apache License
 * Version 2.0, January 2004
 *
 * Copyright (c) 2026 themusaigen
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <parser/parser.hh>

#include <core/types/pair.hh>
#include <core/types/unordered_map.hh>

#include <cstdlib>

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto parser::parse_program() -> untyped_node* {
  return parse_declaration();
}

[[nodiscard]]
auto parser::parse_declaration() -> ast::untyped_node* {
  return parse_statement();
}

[[nodiscard]]
auto parser::parse_statement() -> ast::untyped_node* {
  if (stream_.match(token_kind::let)) {
    auto* decl = ast_arena::alloc<untyped_variable_decl>();
    decl->loc.start = stream_.peek(-1).loc.start;
    decl->kind = node_kind::variable_declaration;
    decl->name = parse_identifier();

    if (decl->name.text.empty()) {
      stream_.consume_before(token_kind::eq);
    }

    if (stream_.match(token_kind::eq)) {
      decl->initializer = parse_expression();

      if (!stream_.match(token_kind::semi)) {
        if (decl->initializer->kind != node_kind::error) {
          report("expected ';'");
        }
        synchronize();
      }
    } else {
      if (!decl->name.text.empty()) {
        report("expected '='");
      }
      synchronize();
      decl->loc.end = stream_.peek(-1).loc.end;
      return error(decl->loc);
    }

    decl->loc.end = stream_.peek(-1).loc.end;
    return decl;
  }

  untyped_node* expr = parse_expression();
  if (expr->kind == node_kind::error) {
    synchronize();
    return expr;
  }

  auto* stmt = ast_arena::alloc<untyped_expr_stmt>();
  stmt->kind = node_kind::expression_statement;
  stmt->expr = expr;
  stmt->discarded = stream_.match(token_kind::semi);
  stmt->loc = expr->loc;

  if (stmt->discarded) {
    stmt->loc.end = stream_.peek(-1).loc.end;
  }

  return stmt;
}

[[nodiscard]]
auto parser::parse_expression(usz precedence) -> untyped_node* {
  static unordered_map<token_kind, pair<usz, usz>> precedences = {
      {token_kind::plus, {1, 2}},
      {token_kind::minus, {1, 2}},
      {token_kind::asterisk, {2, 3}},
      {token_kind::slash, {2, 3}}};

  untyped_node* lhs = parse_primary();

  while (true) {
    auto prec = precedences.find(stream_.peek().kind);
    if (prec == precedences.end()) {
      break;
    }

    if (prec->second.first < precedence) {
      break;
    }

    stream_.advance();

    auto* binary = ast_arena::alloc<untyped_binary_expr>();
    binary->kind = node_kind::binary;
    binary->op = to_operation_kind(stream_.peek(-1).kind);
    binary->left = lhs;
    binary->right = parse_expression(prec->second.second);
    binary->loc = {.start = binary->left->loc.start,
                   .end = binary->right->loc.end};

    lhs = binary;
  }

  return lhs;
}

[[nodiscard]]
auto parser::parse_primary() -> untyped_node* {
  if (stream_.match(token_group::number)) {
    auto* literal = ast_arena::alloc<untyped_number_lit>();
    literal->kind = node_kind::number;
    literal->value = stream_.peek(-1).data;
    literal->loc = stream_.peek(-1).loc;
    return literal;
  }

  if (stream_.match(token_kind::lparen)) {
    u32 start = stream_.peek(-1).loc.start;

    untyped_node* expr = parse_expression();

    // (2 + 2              (2 + 2
    //  ^___^ expanding to ^____^
    expr->loc.start = start;
    if (!stream_.match(token_kind::rparen)) {
      if (expr->kind != node_kind::error) {
        report("expected ')'");
      }
    } else {
      // (2 + 2)                                 (2 + 2)
      // ^____^ if found ')', then can expand to ^_____^
      expr->loc.end = stream_.peek(-1).loc.end;
    }

    return expr;
  }

  return error("expected primary expression");
}

[[nodiscard]]
auto parser::parse_identifier() -> identifier_lit {
  if (!stream_.match(token_group::identifier)) {
    report("expected identifier");
    return {};
  }

  return {stream_.peek(-1).data, stream_.peek(-1).loc};
}

void parser::synchronize() {
  while (!stream_.eof()) {
    if (stream_.match(token_kind::semi)) {
      return;
    }

    if (stream_.check(token_kind::let)) {
      return;
    }

    stream_.advance();
  }
}

void parser::report(string message) {
  if (reporter_) {
    reporter_(
        diagnostic{.message = std::move(message), .loc = stream_.peek().loc});
  }
}

[[nodiscard]]
auto parser::error(string message) -> untyped_node* {
  report(std::move(message));
  return error(stream_.peek().loc);
}

[[nodiscard]]
auto parser::error(source_span loc) -> ast::untyped_node* {
  auto* node = ast_arena::alloc<untyped_error_node>();
  node->kind = node_kind::error;
  node->loc = loc;
  return node;
}

[[nodiscard]]
auto zwang::parse(vector<token> tokens, parser::reporter_type reporter)
    -> ast::untyped_node* {
  return parser{std::move(tokens), std::move(reporter)}.parse_program();
}
