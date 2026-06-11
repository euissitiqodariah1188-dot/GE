module main

import os
import strings
import crypto.md5

// ==================================================
// TOKEN DEFINITIONS
// ==================================================
enum TokenKind {
	kw_ge_main
	kw_ge_outprint
	kw_ge_if
	kw_ge_else
	kw_ge_input_text
	kw_ge_input_keybind
	kw_ge_when
	kw_ge_public
	kw_ge_class
	kw_ge_its
	kw_ge_for
	kw_ge_int
	kw_ge_var
	kw_ge_str
	kw_ge_import
	kw_ge_end
	kw_ge_func
	kw_ge_loop
	kw_ge_asy
	kw_ge_cnn
	kw_ge_datbase
	kw_ge_rppdata
	kw_ge_out
	kw_ge_array
	kw_ge_return
	kw_ge_break
	kw_ge_continue
	kw_ge_switch
	kw_ge_case
	kw_ge_default
	kw_ge_thread
	kw_ge_lock
	kw_ge_unlock
	kw_ge_future
	kw_ge_await
	kw_ge_spawn
	kw_ge_destroy
	kw_ge_event
	kw_ge_call
	kw_ge_listen
	kw_ge_route
	kw_ge_api
	kw_ge_json
	kw_ge_xml
	kw_ge_file
	kw_ge_read
	kw_ge_write
	kw_ge_create
	kw_ge_delete   // old delete
	kw_ge_update
	kw_ge_cache
	kw_ge_mem
	kw_ge_heap
	kw_ge_stack
	// new complex keywords
	kw_ge_classdef
	kw_ge_template
	kw_ge_virtual
	kw_ge_override
	kw_ge_new
	kw_ge_del     // ge.del (destructor / delete keyword baru)
	kw_ge_try
	kw_ge_catch
	kw_ge_throw
	kw_ge_lambda
	kw_ge_namespace
	kw_ge_operator
	// symbols
	lparen
	rparen
	lbrace
	rbrace
	lbracket
	rbracket
	comma
	semicolon
	colon
	dot
	assign
	equal
	not_equal
	less
	greater
	less_equal
	greater_equal
	plus
	minus
	star
	slash
	percent
	arrow
	colon2
	// literals
	identifier
	number
	string_lit
	eof
}

struct Token {
	kind TokenKind
	lit  string
	line int
	col  int
}

// ==================================================
// LEXER
// ==================================================
fn lex(source string) []Token {
	mut tokens := []Token{}
	mut i := 0
	mut line := 1
	mut col := 1
	for i < source.len {
		ch := source[i]
		if ch == ` ` || ch == `\t` {
			i++
			col++
			continue
		}
		if ch == `\n` {
			i++
			line++
			col = 1
			continue
		}
		if ch == `\r` {
			i++
			continue
		}
		if ch == `/` && i+1 < source.len && source[i+1] == `/` {
			for i < source.len && source[i] != `\n` {
				i++
			}
			continue
		}
		if ch == `"` {
			start := i
			i++
			for i < source.len && source[i] != `"` {
				if source[i] == `\\` { i++ }
				i++
			}
			if i < source.len { i++ }
			lit := source[start..i]
			tokens << Token{kind: .string_lit, lit: lit, line: line, col: col}
			col += (i - start)
			continue
		}
		if ch.is_digit() {
			start := i
			for i < source.len && (source[i].is_digit() || source[i] == `.`) {
				i++
			}
			lit := source[start..i]
			tokens << Token{kind: .number, lit: lit, line: line, col: col}
			col += (i - start)
			continue
		}
		if ch.is_letter() || ch == `_` {
			start := i
			for i < source.len && (source[i].is_letter() || source[i].is_digit() || source[i] == `_` || source[i] == `.`) {
				i++
			}
			// jika setelah identifier ada '[', gabungkan isi [...] ke dalam token
			if i < source.len && source[i] == `[` {
				i++ // lewati '['
				for i < source.len && source[i] != `]` {
					i++
				}
				if i < source.len {
					i++ // lewati ']'
				}
			}
			lit := source[start..i]
			mut kind := TokenKind.identifier
			if lit.starts_with('ge.') {
				kind = match lit {
					'ge.main[]' { TokenKind.kw_ge_main }
					'ge.outprint' { TokenKind.kw_ge_outprint }
					'ge.if' { TokenKind.kw_ge_if }
					'ge.else' { TokenKind.kw_ge_else }
					'ge.input[text]' { TokenKind.kw_ge_input_text }
					'ge.input[keybind]' { TokenKind.kw_ge_input_keybind }
					'ge.when' { TokenKind.kw_ge_when }
					'ge.public' { TokenKind.kw_ge_public }
					'ge.class' { TokenKind.kw_ge_class }
					'ge.its' { TokenKind.kw_ge_its }
					'ge.for' { TokenKind.kw_ge_for }
					'ge.int' { TokenKind.kw_ge_int }
					'ge.var' { TokenKind.kw_ge_var }
					'ge.str' { TokenKind.kw_ge_str }
					'ge.import' { TokenKind.kw_ge_import }
					'ge.end' { TokenKind.kw_ge_end }
					'ge.func' { TokenKind.kw_ge_func }
					'ge.loop[]' { TokenKind.kw_ge_loop }
					'ge.asy[def]' { TokenKind.kw_ge_asy }
					'ge.cnn[web]' { TokenKind.kw_ge_cnn }
					'ge.DATbase[]' { TokenKind.kw_ge_datbase }
					'ge.rppdata' { TokenKind.kw_ge_rppdata }
					'ge.out' { TokenKind.kw_ge_out }
					'ge.[]' { TokenKind.kw_ge_array }
					'ge.return' { TokenKind.kw_ge_return }
					'ge.break' { TokenKind.kw_ge_break }
					'ge.continue' { TokenKind.kw_ge_continue }
					'ge.switch' { TokenKind.kw_ge_switch }
					'ge.case' { TokenKind.kw_ge_case }
					'ge.default' { TokenKind.kw_ge_default }
					'ge.thread' { TokenKind.kw_ge_thread }
					'ge.lock' { TokenKind.kw_ge_lock }
					'ge.unlock' { TokenKind.kw_ge_unlock }
					'ge.future' { TokenKind.kw_ge_future }
					'ge.await' { TokenKind.kw_ge_await }
					'ge.spawn' { TokenKind.kw_ge_spawn }
					'ge.destroy' { TokenKind.kw_ge_destroy }
					'ge.event' { TokenKind.kw_ge_event }
					'ge.call' { TokenKind.kw_ge_call }
					'ge.listen' { TokenKind.kw_ge_listen }
					'ge.route' { TokenKind.kw_ge_route }
					'ge.api' { TokenKind.kw_ge_api }
					'ge.json' { TokenKind.kw_ge_json }
					'ge.xml' { TokenKind.kw_ge_xml }
					'ge.file' { TokenKind.kw_ge_file }
					'ge.read' { TokenKind.kw_ge_read }
					'ge.write' { TokenKind.kw_ge_write }
					'ge.create' { TokenKind.kw_ge_create }
					'ge.delete' { TokenKind.kw_ge_delete }  // old delete
					'ge.update' { TokenKind.kw_ge_update }
					'ge.cache' { TokenKind.kw_ge_cache }
					'ge.mem' { TokenKind.kw_ge_mem }
					'ge.heap' { TokenKind.kw_ge_heap }
					'ge.stack' { TokenKind.kw_ge_stack }
					'ge.classdef' { TokenKind.kw_ge_classdef }
					'ge.template' { TokenKind.kw_ge_template }
					'ge.virtual' { TokenKind.kw_ge_virtual }
					'ge.override' { TokenKind.kw_ge_override }
					'ge.new' { TokenKind.kw_ge_new }
					'ge.del' { TokenKind.kw_ge_del }        // new delete
					'ge.try' { TokenKind.kw_ge_try }
					'ge.catch' { TokenKind.kw_ge_catch }
					'ge.throw' { TokenKind.kw_ge_throw }
					'ge.lambda' { TokenKind.kw_ge_lambda }
					'ge.namespace' { TokenKind.kw_ge_namespace }
					'ge.operator' { TokenKind.kw_ge_operator }
					else { TokenKind.identifier }
				}
			}
			tokens << Token{kind: kind, lit: lit, line: line, col: col}
			col += (i - start)
			continue
		}
		match ch {
			`(` { tokens << Token{.lparen, '(', line, col} }
			`)` { tokens << Token{.rparen, ')', line, col} }
			`{` { tokens << Token{.lbrace, '{', line, col} }
			`}` { tokens << Token{.rbrace, '}', line, col} }
			`[` { tokens << Token{.lbracket, '[', line, col} }
			`]` { tokens << Token{.rbracket, ']', line, col} }
			`,` { tokens << Token{.comma, ',', line, col} }
			`;` { tokens << Token{.semicolon, ';', line, col} }
			`.` { tokens << Token{.dot, '.', line, col} }
			`=` {
				if i+1 < source.len && source[i+1] == `=` {
					tokens << Token{.equal, '==', line, col}
					i++
					col++
				} else {
					tokens << Token{.assign, '=', line, col}
				}
			}
			`!` {
				if i+1 < source.len && source[i+1] == `=` {
					tokens << Token{.not_equal, '!=', line, col}
					i++
					col++
				}
			}
			`<` {
				if i+1 < source.len && source[i+1] == `=` {
					tokens << Token{.less_equal, '<=', line, col}
					i++
					col++
				} else {
					tokens << Token{.less, '<', line, col}
				}
			}
			`>` {
				if i+1 < source.len && source[i+1] == `=` {
					tokens << Token{.greater_equal, '>=', line, col}
					i++
					col++
				} else {
					tokens << Token{.greater, '>', line, col}
				}
			}
			`+` { tokens << Token{.plus, '+', line, col} }
			`-` {
				if i+1 < source.len && source[i+1] == `>` {
					tokens << Token{.arrow, '->', line, col}
					i++
					col++
				} else {
					tokens << Token{.minus, '-', line, col}
				}
			}
			`*` { tokens << Token{.star, '*', line, col} }
			`/` { tokens << Token{.slash, '/', line, col} }
			`%` { tokens << Token{.percent, '%', line, col} }
			`:` {
				if i+1 < source.len && source[i+1] == `:` {
					tokens << Token{.colon2, '::', line, col}
					i++
					col++
				} else {
					tokens << Token{.colon, ':', line, col}
				}
			}
			else {}
		}
		i++
		col++
	}
	tokens << Token{kind: .eof, lit: '', line: line, col: col}
	return tokens
}

// ==================================================
// AST NODES
// ==================================================
interface AstNode {}

struct Program {
	stmts []AstNode
}

struct FnDecl {
	name       string
	params     []Param
	return_type string
	body       []AstNode
	is_public  bool
	is_virtual bool
	is_override bool
	is_async   bool
}

struct Param {
	name string
	typ  string
}

struct ClassDef {
	name    string
	base    string
	members []AstNode
}

struct VarDecl {
	name       string
	var_type   string
	init       AstNode
	is_mutable bool
}

struct IfStmt {
	cond      AstNode
	then_body []AstNode
	else_body []AstNode
}

struct ForStmt {
	init_str string
	cond_str string
	incr_str string
	body     []AstNode
}

struct LoopStmt {
	body []AstNode
}

struct ReturnStmt {
	expr AstNode
}

struct BreakStmt {}
struct ContinueStmt {}

struct ExprStmt {
	expr AstNode
}

struct AssignExpr {
	target string
	value  AstNode
}

struct BinaryExpr {
	left  AstNode
	op    TokenKind
	right AstNode
}

struct UnaryExpr {
	op    TokenKind
	right AstNode
}

struct CallExpr {
	name string
	args []AstNode
}

struct MemberAccessExpr {
	object string
	member string
}

struct IdentExpr {
	name string
}

struct NumberLit {
	val string
}

struct StringLit {
	val string
}

struct ArrayLit {
	elements []AstNode
}

struct IndexExpr {
	array AstNode
	index AstNode
}

struct NewExpr {
	class_name string
	args       []AstNode
}

// LambdaExpr sekarang menyimpan string langsung untuk menghindari bug compiler
struct LambdaExpr {
	code string
}

struct TryCatchStmt {
	try_body   []AstNode
	catch_var  string
	catch_body []AstNode
}

struct ThrowStmt {
	expr AstNode
}

struct TemplateFnDecl {
	type_param string
	fn         FnDecl
}

struct NamespaceDef {
	name string
	stmts []AstNode
}

struct OperatorOverload {
	op    TokenKind
	params []Param
	return_type string
	body  []AstNode
}

struct MatchStmt {
	expr  AstNode
	cases []MatchCase
}

struct MatchCase {
	pattern string
	body    []AstNode
}

struct ImportStmt {
	module string
}

// ==================================================
// FUNGSI expr_to_string (ditaruh sebelum Parser)
// ==================================================
fn expr_to_string(expr AstNode) string {
	if expr is NumberLit { return expr.val }
	if expr is StringLit { return '"${expr.val}"' }
	if expr is IdentExpr { return expr.name }
	if expr is BinaryExpr {
		left := expr_to_string(expr.left)
		right := expr_to_string(expr.right)
		op := match expr.op {
			.plus { '+' }
			.minus { '-' }
			.star { '*' }
			.slash { '/' }
			.percent { '%' }
			.equal { '==' }
			.not_equal { '!=' }
			.less { '<' }
			.greater { '>' }
			.less_equal { '<=' }
			.greater_equal { '>=' }
			else { '??' }
		}
		return '${left} ${op} ${right}'
	}
	if expr is UnaryExpr {
		op := if expr.op == .minus { '-' } else { '+' }
		return '${op}${expr_to_string(expr.right)}'
	}
	if expr is CallExpr {
		args := expr.args.map(expr_to_string).join(', ')
		return '${expr.name}(${args})'
	}
	if expr is MemberAccessExpr {
		return '${expr.object}.${expr.member}'
	}
	if expr is IndexExpr {
		return '${expr_to_string(expr.array)}[${expr_to_string(expr.index)}]'
	}
	if expr is ArrayLit {
		elems := expr.elements.map(expr_to_string).join(', ')
		return '[${elems}]'
	}
	if expr is NewExpr {
		args_str := expr.args.map(expr_to_string).join(', ')
		return '&${expr.class_name}{${args_str}}'
	}
	if expr is LambdaExpr {
		return expr.code
	}
	if expr is AssignExpr {
		return '${expr.target} = ${expr_to_string(expr.value)}'
	}
	if expr is VarDecl {
		return '${expr.name} := ${expr_to_string(expr.init)}'
	}
	return ''
}

// ==================================================
// PARSER
// ==================================================
struct Parser {
	tokens []Token
mut:
	pos int
}

fn (mut p Parser) peek() Token {
	if p.pos < p.tokens.len {
		return p.tokens[p.pos]
	}
	return Token{kind: .eof}
}

fn (mut p Parser) advance() Token {
	tok := p.peek()
	p.pos++
	return tok
}

fn (mut p Parser) expect(kind TokenKind) !Token {
	tok := p.advance()
	if tok.kind != kind {
		return error('expected ${kind}, got ${tok.kind} at line ${tok.line}')
	}
	return tok
}

fn (mut p Parser) parse_program() !Program {
	mut stmts := []AstNode{}
	for p.peek().kind != .eof {
		stmts << p.parse_top_level()!
	}
	return Program{stmts: stmts}
}

fn (mut p Parser) parse_top_level() !AstNode {
	tok := p.peek()
	if tok.kind == .kw_ge_main {
		p.advance()
		p.expect(.lbrace)!
		mut body := []AstNode{}
		for p.peek().kind != .rbrace {
			body << p.parse_statement()!
		}
		p.advance()
		return FnDecl{name: 'main', return_type: 'void', body: body, is_public: true}
	}
	if tok.kind == .kw_ge_func { return p.parse_fn_decl()! }
	if tok.kind == .kw_ge_class || tok.kind == .kw_ge_classdef { return p.parse_class_def()! }
	if tok.kind in [.kw_ge_var, .kw_ge_int, .kw_ge_str] { return p.parse_var_decl()! }
	if tok.kind == .kw_ge_import { return p.parse_import()! }
	if tok.kind == .kw_ge_namespace { return p.parse_namespace()! }
	if tok.kind == .kw_ge_template { return p.parse_template_fn()! }
	if tok.kind == .kw_ge_operator { return p.parse_operator_overload()! }
	return error('unexpected top-level token ${tok.kind} at line ${tok.line}')
}

fn (mut p Parser) parse_fn_decl() !AstNode {
	p.advance()
	is_public := if p.peek().kind == .kw_ge_public { p.advance(); true } else { false }
	is_virtual := if p.peek().kind == .kw_ge_virtual { p.advance(); true } else { false }
	is_override := if p.peek().kind == .kw_ge_override { p.advance(); true } else { false }
	is_async := if p.peek().kind == .kw_ge_asy { p.advance(); true } else { false }
	name := p.advance().lit
	p.expect(.lparen)!
	mut params := []Param{}
	if p.peek().kind != .rparen {
		for {
			param_name := p.advance().lit
			// default type = 'int' jika tidak ada tipe
			param_type := if p.peek().kind == .colon {
				p.advance()
				p.advance().lit
			} else { 'int' }
			params << Param{name: param_name, typ: param_type}
			if p.peek().kind == .comma { p.advance() } else { break }
		}
	}
	p.expect(.rparen)!
	mut return_type := ''
	if p.peek().kind == .colon {
		p.advance()
		return_type = p.advance().lit
	}
	p.expect(.lbrace)!
	mut body := []AstNode{}
	for p.peek().kind != .rbrace { body << p.parse_statement()! }
	p.advance()
	// deteksi tipe return dari isi body jika belum dideklarasikan
	if return_type == '' {
		for b in body {
			if b is ReturnStmt && !(b.expr is IdentExpr) {
				return_type = 'int'
				break
			}
		}
	}
	return FnDecl{name: name, params: params, return_type: return_type, body: body,
		is_public: is_public, is_virtual: is_virtual, is_override: is_override, is_async: is_async}
}

fn (mut p Parser) parse_class_def() !AstNode {
	p.advance()
	name := p.advance().lit
	mut base := ''
	if p.peek().kind == .colon { p.advance(); base = p.advance().lit }
	p.expect(.lbrace)!
	mut members := []AstNode{}
	for p.peek().kind != .rbrace { members << p.parse_statement()! }
	p.advance()
	return ClassDef{name: name, base: base, members: members}
}

fn (mut p Parser) parse_var_decl() !AstNode {
	tok := p.advance()
	mut var_type := ''
	if tok.kind == .kw_ge_int { var_type = 'int' }
	if tok.kind == .kw_ge_str { var_type = 'string' }
	if tok.kind == .kw_ge_var { var_type = 'auto' }
	name := p.advance().lit
	mut init := AstNode(IdentExpr{})
	if p.peek().kind == .assign {
		p.advance()
		init = p.parse_expression()!
	}
	return VarDecl{name: name, var_type: var_type, init: init, is_mutable: true}
}

fn (mut p Parser) parse_import() !AstNode {
	p.advance()
	if p.peek().kind == .lbracket {
		p.advance()
		p.advance()
		p.expect(.rbracket)!
		p.expect(.lbracket)!
	}
	mod := p.advance().lit
	if p.peek().kind == .rbracket { p.advance() }
	return ImportStmt{module: mod}
}

fn (mut p Parser) parse_namespace() !AstNode {
	p.advance()
	name := p.advance().lit
	p.expect(.lbrace)!
	mut stmts := []AstNode{}
	for p.peek().kind != .rbrace { stmts << p.parse_top_level()! }
	p.advance()
	return NamespaceDef{name: name, stmts: stmts}
}

fn (mut p Parser) parse_template_fn() !AstNode {
	p.advance()
	type_param := p.advance().lit
	p.expect(.kw_ge_func)!
	fn_decl := p.parse_fn_decl()!
	if fn_decl is FnDecl {
		return TemplateFnDecl{type_param: type_param, fn: fn_decl}
	}
	return error('expected function declaration after template')
}

fn (mut p Parser) parse_operator_overload() !AstNode {
	p.advance()
	op_tok := p.advance()
	params := [Param{name: 'lhs', typ: 'auto'}, Param{name: 'rhs', typ: 'auto'}]
	return_type := p.advance().lit
	p.expect(.lbrace)!
	mut body := []AstNode{}
	for p.peek().kind != .rbrace { body << p.parse_statement()! }
	p.advance()
	return OperatorOverload{op: op_tok.kind, params: params, return_type: return_type, body: body}
}

fn (mut p Parser) parse_statement() !AstNode {
	tok := p.peek()
	if tok.kind == .kw_ge_if { return p.parse_if()! }
	if tok.kind == .kw_ge_for { return p.parse_for()! }
	if tok.kind == .kw_ge_loop { return p.parse_loop()! }
	if tok.kind == .kw_ge_return { return p.parse_return()! }
	if tok.kind == .kw_ge_break { p.advance(); return BreakStmt{} }
	if tok.kind == .kw_ge_continue { p.advance(); return ContinueStmt{} }
	if tok.kind == .kw_ge_switch { return p.parse_switch()! }
	if tok.kind == .kw_ge_try { return p.parse_try_catch()! }
	if tok.kind in [.kw_ge_var, .kw_ge_int, .kw_ge_str] { return p.parse_var_decl()! }
	// handle ge.outprint(...)
	if tok.kind == .kw_ge_outprint {
		p.advance()
		p.expect(.lparen)!
		mut args := []AstNode{}
		if p.peek().kind != .rparen {
			for {
				args << p.parse_expression()!
				if p.peek().kind == .comma { p.advance() } else { break }
			}
		}
		p.expect(.rparen)!
		return ExprStmt{expr: CallExpr{name: 'println', args: args}}
	}
	expr := p.parse_expression()!
	return ExprStmt{expr: expr}
}

fn (mut p Parser) parse_if() !AstNode {
	p.advance()
	p.expect(.lparen)!
	cond := p.parse_expression()!
	p.expect(.rparen)!
	p.expect(.lbrace)!
	mut then_body := []AstNode{}
	for p.peek().kind != .rbrace { then_body << p.parse_statement()! }
	p.advance()
	mut else_body := []AstNode{}
	if p.peek().kind == .kw_ge_else {
		p.advance()
		p.expect(.lbrace)!
		for p.peek().kind != .rbrace { else_body << p.parse_statement()! }
		p.advance()
	}
	return IfStmt{cond: cond, then_body: then_body, else_body: else_body}
}

fn (mut p Parser) parse_for() !AstNode {
	p.advance()
	p.expect(.lparen)!
	init_ast := p.parse_var_decl() or { p.parse_expression()! }
	_ := p.expect(.semicolon)!
	cond_ast := p.parse_expression()!
	_ := p.expect(.semicolon)!
	incr_ast := p.parse_expression()!
	p.expect(.rparen)!
	p.expect(.lbrace)!
	mut body := []AstNode{}
	for p.peek().kind != .rbrace { body << p.parse_statement()! }
	p.advance()
	return ForStmt{
		init_str: expr_to_string(init_ast)
		cond_str: expr_to_string(cond_ast)
		incr_str: expr_to_string(incr_ast)
		body: body
	}
}

fn (mut p Parser) parse_loop() !AstNode {
	p.advance()
	p.expect(.lbracket)!
	p.expect(.rbracket)!
	p.expect(.lbrace)!
	mut body := []AstNode{}
	for p.peek().kind != .rbrace { body << p.parse_statement()! }
	p.advance()
	return LoopStmt{body: body}
}

fn (mut p Parser) parse_return() !AstNode {
	p.advance()
	if p.peek().kind == .lbrace || p.peek().kind == .rbrace {
		return ReturnStmt{expr: IdentExpr{}}
	}
	expr := p.parse_expression()!
	return ReturnStmt{expr: expr}
}

fn (mut p Parser) parse_switch() !AstNode {
	p.advance()
	p.expect(.lparen)!
	expr := p.parse_expression()!
	p.expect(.rparen)!
	p.expect(.lbrace)!
	mut cases := []MatchCase{}
	for p.peek().kind != .rbrace {
		mut pat := ''
		if p.peek().kind == .kw_ge_case {
			p.advance()
			pat = p.advance().lit
		} else if p.peek().kind == .kw_ge_default {
			p.advance()
			pat = '_'
		}
		p.expect(.colon)!
		mut body := []AstNode{}
		for p.peek().kind != .rbrace && p.peek().kind != .kw_ge_case && p.peek().kind != .kw_ge_default {
			body << p.parse_statement()!
		}
		cases << MatchCase{pattern: pat, body: body}
	}
	p.advance()
	return MatchStmt{expr: expr, cases: cases}
}

fn (mut p Parser) parse_try_catch() !AstNode {
	p.advance()
	p.expect(.lbrace)!
	mut try_body := []AstNode{}
	for p.peek().kind != .rbrace { try_body << p.parse_statement()! }
	p.advance()
	p.expect(.kw_ge_catch)!
	p.expect(.lparen)!
	catch_var := p.advance().lit
	p.expect(.rparen)!
	p.expect(.lbrace)!
	mut catch_body := []AstNode{}
	for p.peek().kind != .rbrace { catch_body << p.parse_statement()! }
	p.advance()
	return TryCatchStmt{try_body: try_body, catch_var: catch_var, catch_body: catch_body}
}

fn (mut p Parser) parse_expression() !AstNode {
	return p.parse_assignment()!
}

fn (mut p Parser) parse_assignment() !AstNode {
	left := p.parse_or()!
	if p.peek().kind == .assign {
		p.advance()
		value := p.parse_assignment()!
		if left is IdentExpr {
			return AssignExpr{target: left.name, value: value}
		}
		if left is MemberAccessExpr {
			return AssignExpr{target: '${left.object}.${left.member}', value: value}
		}
	}
	return left
}

fn (mut p Parser) parse_or() !AstNode {
	mut left := p.parse_and()!
	for p.peek().kind in [.equal, .not_equal, .less, .greater, .less_equal, .greater_equal] {
		op := p.advance().kind
		right := p.parse_and()!
		left = BinaryExpr{left: left, op: op, right: right}
	}
	return left
}

fn (mut p Parser) parse_and() !AstNode {
	mut left := p.parse_term()!
	for p.peek().kind in [.plus, .minus] {
		op := p.advance().kind
		right := p.parse_term()!
		left = BinaryExpr{left: left, op: op, right: right}
	}
	return left
}

fn (mut p Parser) parse_term() !AstNode {
	mut left := p.parse_unary()!
	for p.peek().kind in [.star, .slash, .percent] {
		op := p.advance().kind
		right := p.parse_unary()!
		left = BinaryExpr{left: left, op: op, right: right}
	}
	return left
}

fn (mut p Parser) parse_unary() !AstNode {
	if p.peek().kind in [.minus, .plus] {
		op := p.advance().kind
		right := p.parse_unary()!
		return UnaryExpr{op: op, right: right}
	}
	return p.parse_primary()!
}

fn (mut p Parser) parse_primary() !AstNode {
	tok := p.advance()
	if tok.kind == .number { return NumberLit{val: tok.lit} }
	if tok.kind == .string_lit { return StringLit{val: tok.lit[1..tok.lit.len-1]} }
	if tok.kind == .identifier {
		if p.peek().kind == .lparen {
			p.advance()
			mut args := []AstNode{}
			if p.peek().kind != .rparen {
				for {
					args << p.parse_expression()!
					if p.peek().kind == .comma { p.advance() } else { break }
				}
			}
			p.expect(.rparen)!
			return CallExpr{name: tok.lit, args: args}
		}
		if p.peek().kind == .lbracket {
			p.advance()
			index := p.parse_expression()!
			p.expect(.rbracket)!
			return IndexExpr{array: IdentExpr{name: tok.lit}, index: index}
		}
		if p.peek().kind == .dot {
			p.advance()
			member := p.advance().lit
			return MemberAccessExpr{object: tok.lit, member: member}
		}
		return IdentExpr{name: tok.lit}
	}
	if tok.kind == .kw_ge_its { return IdentExpr{name: 'self'} }
	if tok.kind == .kw_ge_new {
		class_name := p.advance().lit
		p.expect(.lparen)!
		mut args := []AstNode{}
		if p.peek().kind != .rparen {
			for {
				args << p.parse_expression()!
				if p.peek().kind == .comma { p.advance() } else { break }
			}
		}
		p.expect(.rparen)!
		return NewExpr{class_name: class_name, args: args}
	}
	if tok.kind == .kw_ge_lambda {
		p.expect(.lparen)!
		mut params := []Param{}
		if p.peek().kind != .rparen {
			for {
				pname := p.advance().lit
				mut ptype := 'auto'
				if p.peek().kind == .colon {
					p.advance()
					ptype = p.advance().lit
				}
				params << Param{name: pname, typ: ptype}
				if p.peek().kind == .comma { p.advance() } else { break }
			}
		}
		p.expect(.rparen)!
		mut ret_typ := ''
		if p.peek().kind == .arrow {
			p.advance()
			ret_typ = p.advance().lit
		}
		p.expect(.lbrace)!
		mut body := []AstNode{}
		for p.peek().kind != .rbrace { body << p.parse_statement()! }
		p.advance()
		// Build code string langsung
		mut code := 'fn ['
		for i, param in params {
			if i > 0 { code += ', ' }
			code += param.name
		}
		code += '] '
		if ret_typ != '' { code += '${ret_typ} ' }
		code += '{ ... }'
		return LambdaExpr{code: code}
	}
	if tok.kind == .kw_ge_input_text {
		return CallExpr{name: 'os.get_line', args: []}
	}
	if tok.kind == .lparen {
		expr := p.parse_expression()!
		p.expect(.rparen)!
		return expr
	}
	if tok.kind == .lbracket {
		mut elems := []AstNode{}
		if p.peek().kind != .rbracket {
			for {
				elems << p.parse_expression()!
				if p.peek().kind == .comma { p.advance() } else { break }
			}
		}
		p.expect(.rbracket)!
		return ArrayLit{elements: elems}
	}
	return error('unexpected token in expression: ${tok.lit}')
}

// ==================================================
// OPTIMIZER (GEwwr) - constant folding without mutation
// ==================================================
fn optimize(prog Program) Program {
	return Program{stmts: prog.stmts.map(optimize_node)}
}

fn optimize_node(node AstNode) AstNode {
	if node is FnDecl {
		return FnDecl{
			name: node.name
			params: node.params
			return_type: node.return_type
			body: optimize_body(node.body)
			is_public: node.is_public
			is_virtual: node.is_virtual
			is_override: node.is_override
			is_async: node.is_async
		}
	}
	if node is BinaryExpr {
		left := optimize_node(node.left)
		right := optimize_node(node.right)
		mut left_val := ''
		mut right_val := ''
		if left is NumberLit { left_val = left.val }
		if right is NumberLit { right_val = right.val }
		if left_val != '' && right_val != '' {
			lval := left_val.f64()
			rval := right_val.f64()
			result := match node.op {
				.plus { lval + rval }
				.minus { lval - rval }
				.star { lval * rval }
				.slash { lval / rval }
				else {
					return BinaryExpr{
						left: left
						op: node.op
						right: right
					}
				}
			}
			return NumberLit{val: result.str()}
		}
		return BinaryExpr{
			left: left
			op: node.op
			right: right
		}
	}
	return node
}

fn optimize_body(body []AstNode) []AstNode {
	return body.map(optimize_node)
}

// ==================================================
// CLEANER (GEinter)
// ==================================================
fn clean(prog Program) Program {
	return Program{stmts: prog.stmts.map(clean_node)}
}

fn clean_node(node AstNode) AstNode {
	return node
}

// ==================================================
// VALIDATOR (GEssp)
// ==================================================
fn validate(prog Program) ! {
	mut names := map[string]bool{}
	for stmt in prog.stmts {
		if stmt is FnDecl {
			if stmt.name in names { return error('duplicate function ${stmt.name}') }
			names[stmt.name] = true
		}
		if stmt is ClassDef {
			if stmt.name in names { return error('duplicate class ${stmt.name}') }
			names[stmt.name] = true
		}
	}
}

// ==================================================
// CODE GENERATOR (VLang Translator)
// ==================================================
fn generate_v(prog Program) string {
	mut out := strings.new_builder(1000)
	out.writeln('import os')
	out.writeln('')
	for stmt in prog.stmts {
		gen_node(stmt, mut out, 0)
	}
	return out.str()
}

fn gen_node(node AstNode, mut out strings.Builder, indent int) {
	ind := '    '.repeat(indent)
	if node is FnDecl {
		mut sig := if node.is_public { 'pub ' } else { '' }
		if node.is_async { sig += 'async ' }
		sig += 'fn ${node.name}('
		for i, param in node.params {
			if i > 0 { sig += ', ' }
			sig += '${param.name} ${param.typ}'
		}
		sig += ')'
		if node.return_type != '' && node.return_type != 'void' {
			sig += ' ${node.return_type}'
		}
		out.writeln(ind + sig + ' {')
		for b in node.body { gen_node(b, mut out, indent+1) }
		out.writeln(ind + '}')
	}
	else if node is ClassDef {
		mut struct_def := 'struct ${node.name} {\n'
		if node.base != '' {
			struct_def += ind + '    ${node.base}\n'
		}
		for m in node.members {
			if m is VarDecl {
				struct_def += ind + '    ${m.name} '
				if m.var_type != 'auto' { struct_def += m.var_type }
				struct_def += '\n'
			}
		}
		struct_def += ind + '}'
		out.writeln(ind + struct_def)
		for m in node.members {
			if m is FnDecl {
				mut method := if m.is_public { 'pub ' } else { '' }
				if m.is_virtual { /* interface handle */ }
				method += 'fn (mut self ${node.name}) ${m.name}('
				for i, param in m.params {
					if i > 0 { method += ', ' }
					method += '${param.name} ${param.typ}'
				}
				method += ')'
				if m.return_type != '' && m.return_type != 'void' {
					method += ' ${m.return_type}'
				}
				method += ' {'
				out.writeln(ind + method)
				for b in m.body { gen_node(b, mut out, indent+1) }
				out.writeln(ind + '}')
			}
		}
	}
	else if node is VarDecl {
		mut decl := ind
		if node.is_mutable { decl += 'mut ' }
		decl += '${node.name} := '
		decl += expr_to_string(node.init)
		out.writeln(decl)
	}
	else if node is IfStmt {
		out.writeln(ind + 'if ${expr_to_string(node.cond)} {')
		for b in node.then_body { gen_node(b, mut out, indent+1) }
		if node.else_body.len > 0 {
			out.writeln(ind + '} else {')
			for b in node.else_body { gen_node(b, mut out, indent+1) }
		}
		out.writeln(ind + '}')
	}
	else if node is ForStmt {
		out.write_string(ind + 'for ${node.init_str}; ${node.cond_str}; ${node.incr_str} {')
		for b in node.body { gen_node(b, mut out, indent+1) }
		out.writeln(ind + '}')
	}
	else if node is LoopStmt {
		out.writeln(ind + 'for {')
		for b in node.body { gen_node(b, mut out, indent+1) }
		out.writeln(ind + '}')
	}
	else if node is ReturnStmt {
		if node.expr is IdentExpr {
			out.writeln(ind + 'return')
		} else {
			out.writeln(ind + 'return ${expr_to_string(node.expr)}')
		}
	}
	else if node is BreakStmt { out.writeln(ind + 'break') }
	else if node is ContinueStmt { out.writeln(ind + 'continue') }
	else if node is ExprStmt {
		out.writeln(ind + expr_to_string(node.expr))
	}
	else if node is AssignExpr {
		out.writeln(ind + '${node.target} = ${expr_to_string(node.value)}')
	}
	else if node is ImportStmt {
		out.writeln(ind + 'import ${node.module}')
	}
	else if node is MatchStmt {
		out.writeln(ind + 'match ${expr_to_string(node.expr)} {')
		for case in node.cases {
			pat := if case.pattern == '_' { 'else' } else { case.pattern }
			out.writeln(ind + '    ${pat} {')
			for b in case.body { gen_node(b, mut out, indent+2) }
			out.writeln(ind + '    }')
		}
		out.writeln(ind + '}')
	}
	else if node is TryCatchStmt {
		out.writeln(ind + '{')
		for b in node.try_body { gen_node(b, mut out, indent+1) }
		out.writeln(ind + '} or { err in')
		out.writeln(ind + '    ${node.catch_var} := err')
		for b in node.catch_body { gen_node(b, mut out, indent+1) }
		out.writeln(ind + '}')
	}
	else if node is ThrowStmt {
		out.writeln(ind + 'return error(${expr_to_string(node.expr)})')
	}
	else if node is NewExpr {
		args_str := node.args.map(expr_to_string).join(', ')
		out.writeln(ind + '&${node.class_name}{${args_str}}')
	}
	else if node is LambdaExpr {
		out.writeln(ind + node.code)
	}
	else if node is TemplateFnDecl {
		gen_node(FnDecl{
			name: node.fn.name + '[T]',
			params: node.fn.params,
			return_type: node.fn.return_type,
			body: node.fn.body,
			is_public: node.fn.is_public
		}, mut out, indent)
	}
	else if node is NamespaceDef {
		out.writeln(ind + 'module ${node.name}')
		for s in node.stmts { gen_node(s, mut out, indent) }
	}
	else if node is OperatorOverload {
		op_sym := match node.op {
			.plus { '+' }
			.minus { '-' }
			.star { '*' }
			.slash { '/' }
			else { '??' }
		}
		out.write_string(ind + 'fn (a ${node.params[0].typ}) ${op_sym} (b ${node.params[1].typ}) ${node.return_type} {')
		out.writeln('')
		for b in node.body { gen_node(b, mut out, indent+1) }
		out.writeln(ind + '}')
	}
}

// ==================================================
// CACHE ENGINE (Gcache)
// ==================================================
const cache_dir = 'Gcache'

fn ensure_cache_dir() ! {
	if !os.exists(cache_dir) { os.mkdir(cache_dir)! }
}

fn cache_store(source_hash string, v_code string) {
	ensure_cache_dir() or { return }
	os.write_file('${cache_dir}/${source_hash}.gec', v_code) or { }
}

fn cache_load(source_hash string) ?string {
	ensure_cache_dir() or { return none }
	return os.read_file('${cache_dir}/${source_hash}.gec') or { return none }
}

// ==================================================
// MAIN
// ==================================================
fn main() {
	mut args := os.args.clone()
	if args.len < 2 {
		eprintln('GE Programming Language')
		eprintln('Usage: ge <filename.ge>')
		return
	}
	filename := args[1]
	source := os.read_file(filename) or {
		eprintln('Error reading file: ${err}')
		return
	}
	hash := md5.sum(source.bytes()).hex()

	if cached_code := cache_load(hash) {
		tmp_v := os.temp_dir() + '/ge_cached.v'
		os.write_file(tmp_v, cached_code) or { panic(err) }
		os.system('v run ${tmp_v}')
		return
	}

	tokens := lex(source)
	mut parser := Parser{tokens: tokens, pos: 0}
	prog := parser.parse_program() or {
		eprintln('Parse error: ${err}')
		return
	}
	validate(prog) or {
		eprintln('Validation error: ${err}')
		return
	}
	opt_prog := optimize(prog)
	clean_prog := clean(opt_prog)
	v_code := generate_v(clean_prog)
	cache_store(hash, v_code)

	tmp_v := os.temp_dir() + '/ge_output.v'
	os.write_file(tmp_v, v_code) or { panic(err) }
	println('Compiled successfully. Running...')
	os.system('v run ${tmp_v}')
}