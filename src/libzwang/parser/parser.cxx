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

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto parser::parse_program() -> untyped_node* {
  return parse_declaration();
}

[[nodiscard]]
auto parser::parse_declaration() -> ast::untyped_node* {
  if (stream_.check(token_kind::fn)) {
    return parse_fn();
  }

  return parse_statement();
}

[[nodiscard]]
auto parser::parse_fn() -> ast::untyped_node* {
  if (!stream_.match(token_kind::fn)) {
    auto* err = error("expected 'fn'");
    synchronize();
    return err;
  }

  // fn main() {}
  source_span loc{stream_.peek(-1).loc};

  maybe<identifier_lit> identifier = parse_identifier();
  if (!identifier) {
    stream_.consume_one_before(
        token_kind::lparen, token_kind::rparen, token_kind::lcurly);
  }

  if (stream_.match(token_kind::lparen)) {
    // TODO: parse parameters here, or in another function
    if (!stream_.match(token_kind::rparen)) {
      report("expected ')'");

      // ( @ { func body } --> eat @
      // ( { { func body } --> eat {
      // ( { func body } --> do nothing
      stream_.consume_one_before(token_kind::lcurly);
    }
  } else if (stream_.check(token_kind::rparen)) {
    // fn main) { func body }
    report("expected '('");
    stream_.advance();
  }

  if (stream_.check(token_kind::lcurly)) {
    auto* decl = ast_arena::alloc<untyped_function_decl>();
    decl->kind = node_kind::function_declaration;
    decl->body = parse_block();
    decl->name = identifier;
    decl->loc = loc;
    decl->loc.end = decl->body->loc.end;
    return decl;
  }

  report("expected '{'");
  synchronize();
  loc.end = stream_.peek(-1).loc.end;
  return error(loc);
}

[[nodiscard]]
auto parser::parse_statement() -> ast::untyped_node* {
  if (stream_.check(token_kind::let)) {
    return parse_variable_declaration();
  }

  return parse_expr_stmt();
}

[[nodiscard]] auto parser::parse_if() -> ast::untyped_node* {
  if (!stream_.match(token_kind::if_)) {
    auto* err = error("expected 'if'");
    synchronize();
    return err;
  }

  source_span loc{stream_.peek(-1).loc};

  // if 2 == 1 {
  // if \\\\ {
  // if \\\\ { {

  untyped_node* condition{parse_expression()};
  untyped_node* then_branch{parse_block()};
  untyped_node* else_branch{nullptr};

  if (stream_.match(token_kind::else_)) {
    else_branch = parse_block();
  }

  loc.end = stream_.peek(-1).loc.end;

  auto* if_ = ast_arena::alloc<untyped_if_expr>();
  if_->kind = node_kind::if_expression;
  if_->loc = loc;
  if_->condition = condition;
  if_->then_branch = then_branch;
  if_->else_branch = else_branch;
  return if_;
}

[[nodiscard]]
auto parser::parse_block() -> ast::untyped_node* {
  if (!stream_.match(token_kind::lcurly)) {
    auto* err = error("expected '{'");
    synchronize();
    return err;
  }

  const auto scratch_checkpoint = scratch_buffer_.size();

  source_span loc{stream_.peek(-1).loc};
  while (!stream_.eof() && !stream_.check(token_kind::rcurly)) {
    const auto start_pos = stream_.offset();

    scratch_buffer_.push_back(parse_statement());

    if (stream_.offset() == start_pos) {
      stream_.advance();
    }
  }

  if (stream_.match(token_kind::rcurly)) {
    loc.end = stream_.peek(-1).loc.end;
  } else {
    report("expected '}'");
    // EOF at this path, no synchronize.

    if (scratch_buffer_.size() > scratch_checkpoint) {
      loc.end = scratch_buffer_.back()->loc.end;
    }
  }

  auto* block = ast_arena::alloc<untyped_block_expr>();
  block->kind = node_kind::block;
  block->loc = loc;
  block->body =
      ast_arena::alloc_span(span{scratch_buffer_}.subspan(scratch_checkpoint));
  scratch_buffer_.resize(scratch_checkpoint);
  return block;
}

[[nodiscard]]
auto parser::parse_variable_declaration() -> ast::untyped_node* {
  if (!stream_.match(token_kind::let)) {
    auto* err = error("expected 'let'");
    synchronize();
    return err;
  }

  source_span loc{stream_.peek(-1).loc};

  maybe<identifier_lit> identifier = parse_identifier();
  if (!identifier) {
    stream_.consume_one_before(token_kind::eq);
  }

  if (stream_.match(token_kind::eq)) {
    auto* decl = ast_arena::alloc<untyped_variable_decl>();
    decl->kind = node_kind::variable_declaration;
    decl->name = identifier;
    decl->initializer = parse_expression();
    decl->loc = loc;

    if (stream_.match(token_kind::semi)) {
      decl->loc.end = stream_.peek(-1).loc.end;
    } else {
      decl->loc.end = decl->initializer->loc.end;

      report("expected ';'");
      synchronize();
    }

    return decl;
  }

  report("expected '='");
  synchronize();
  loc.end = stream_.peek(-1).loc.end;
  return error(loc);
}

[[nodiscard]]
auto parser::parse_expr_stmt() -> ast::untyped_node* {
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
      {token_kind::eqeq, {1, 2}},
      {token_kind::plus, {3, 4}},
      {token_kind::minus, {3, 4}},
      {token_kind::asterisk, {5, 6}},
      {token_kind::slash, {5, 6}}};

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

  if (stream_.match(token_group::identifier)) {
    auto* variable = ast_arena::alloc<untyped_variable_expr>();
    variable->kind = node_kind::variable;
    variable->name = stream_.peek(-1).data;
    variable->loc = stream_.peek(-1).loc;
    return variable;
  }

  if (stream_.check(token_kind::lcurly)) {
    return parse_block();
  }

  if (stream_.check(token_kind::if_)) {
    return parse_if();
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

  return error("expected expression");
}

[[nodiscard]]
auto parser::parse_identifier() -> maybe<identifier_lit> {
  if (!stream_.match(token_group::identifier)) {
    report("expected identifier");
    return nothing();
  }

  return some(identifier_lit{.text = stream_.peek(-1).data,
                             .loc = stream_.peek(-1).loc});
}

void parser::synchronize() {
  usz depth{0};
  while (!stream_.eof()) {
    if (depth == 0) {
      if (stream_.match(token_kind::semi)) {
        return;
      }

      if (stream_.check(token_kind::let, token_kind::fn, token_kind::rcurly) ||
          stream_.peek().bol) {
        return;
      }
    }

    if (stream_.match(token_kind::lcurly)) {
      ++depth;
      continue;
    }

    if (depth > 0 && stream_.match(token_kind::rcurly)) {
      --depth;
      continue;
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
