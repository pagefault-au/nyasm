// Iroha instruction database
// The generator compiled me from the Iroha Instruction Database!
// Please don't edit me directly!  >//w//<
// Copyright (c) 2026 pushfq, anakatt, and contributors
// Database tables adapted for C by the Iroha generator.
// SPDX-License-Identifier: CC-BY-4.0
// https://creativecommons.org/licenses/by/4.0/

package iroha

import "core:c"

IROHA_LIBRARY :: #config(IROHA_LIBRARY, "")
IROHA_SYSTEM :: #config(IROHA_SYSTEM, false)

when IROHA_LIBRARY != "" {
	when !#exists(IROHA_LIBRARY) {
		#panic("IROHA_LIBRARY does not exist")
	}
	foreign import lib { IROHA_LIBRARY }
} else when IROHA_SYSTEM {
	foreign import lib "system:nyasm"
} else when ODIN_OS == .Windows && #exists("../../build/Release/nyasm.lib") {
	foreign import lib "../../build/Release/nyasm.lib"
} else when ODIN_OS == .Windows && #exists("../../build/nyasm.lib") {
	foreign import lib "../../build/nyasm.lib"
} else when ODIN_OS != .Windows && #exists("../../build/libnyasm.a") {
	foreign import lib "../../build/libnyasm.a"
} else {
	#panic("nyasm is not built")
}

Reader :: #type proc "c" (context_: rawptr, request: ^Read) -> Value

Sink :: #type proc "c" (context_: rawptr, effect: u32, iteration: u64, slots: ^Value)

Detail :: u16

Decoder :: #type proc "c" (
	ctx: ^Context,
	ea: u32,
	text: [^]u8,
	length: c.size_t,
	match: ^Match,
	info: ^Decode_Info,
) -> Error

Token_Sink :: #type proc "c" (user: rawptr, kind: Token, text: [^]c.char, length: c.size_t)

Resolver :: #type proc "c" (
	user: rawptr,
	address: u64,
	text: [^]c.char,
	capacity: c.size_t,
) -> c.size_t

Encoder :: #type proc "c" (
	ctx: ^Context,
	request: ^Encode_Request,
	layout: ^Template,
	out: ^Encoded,
) -> Error

Formatter :: #type proc "c" (ctx: ^Context, step: ^Step, operand: c.int, out: ^Text) -> Error

Value :: struct {
	bits: u64,
	width: u8,
}

Buffer :: struct {
	words: [^]u64,
	capacity: c.size_t,
}

Workspace :: struct {
	scratch: Buffer,
	result: Buffer,
}

Type :: struct {
	kind: u32,
	width: u32,
	lanes: u32,
}

Location :: struct {
	kind: u32,
	index: u32,
	lane: u32,
}

Input :: struct {
	location: Location,
	value: Value,
}

Read :: struct {
	location: Location,
	width: u32,
	space: u32,
	service: Service,
	address: Value,
	segment: Value,
	iteration: u64,
}

Operand_View :: struct {
	reg: u32,
	width: u32,
	lanes: u32,
	base: u16,
	index: u16,
	segment_reg: u16,
	selector: u16,
	mask: u16,
	scale: u8,
	index_shift: u8,
	index_kind: u8,
	address: u8,
	immediate: u8,
	flags: u8,
	encoded_bits: u8,
	segment: u8,
	broadcast: u8,
	broadcast_from: u8,
	rounding: u8,
	sae: u8,
	zeroing: u8,
	swizzle: u8,
	conversion: u8,
	eviction_hint: u8,
	pack: u8,
	static_broadcast: u8,
	mask_mode: u8,
	value: u64,
	raw: u64,
}

Query :: struct {
	width: u32,
	inputs: [^]Input,
	count: u32,
	limit: u32,
	lanes: u32,
	address_width: u32,
	stack_width: u32,
	operands: ^Operand_View,
	operand_count: u32,
}

Expression :: struct {
	op: u32,
	width: u32,
	x: u32,
	y: u32,
	z: u32,
	kind: u32,
	bits: u64,
}

Output :: struct {
	status: u32,
	value: u32,
	written: u32,
	defined: u32,
	completion: u32,
	mask: u32,
	lanes: u32,
}

Memory_Effect :: struct {
	space: u32,
	value: u32,
	address: u16,
	segment: u16,
	guard: u16,
	fault: u16,
	lanes: u16,
	operand: u16,
	last_expression: u16,
	width: u8,
	kind: u8,
}

Form_Layout :: struct {
	word: u32,
	width: u8,
	vl: u8,
	vsew: u8,
	bound: u8,
}

Function :: struct {
	status: u32,
	count: u32,
	outputs: u32,
	inputs: u32,
	rows: u32,
	effects: u32,
	completion: u32,
	scratch_words: c.size_t,
	result_words: c.size_t,
	words: [^]u64,
	regions: u32,
	layout: Form_Layout,
}

Region :: struct {
	guard: u32,
	first: u32,
	last: u32,
	index: u32,
	completion: u32,
	end: u32,
	first_effect: u32,
	effects: u32,
	carries: u32,
}

Phi :: struct {
	initial: u32,
	parameter: u32,
	next: u32,
	exit: u32,
}

Carry :: struct {
	location: Location,
	value: Phi,
	mask: Phi,
}

Evaluation :: struct {
	inputs: [^]Input,
	count: u32,
	slots: [^]Value,
	capacity: u32,
	read: Reader,
	sink: Sink,
	context_: rawptr,
	region: u32,
	iteration: u64,
}

Instruction :: struct {
	ea: u32,
	size: u16,
	form: u16,
	using _: struct #raw_union {
		bytes: [INLINE_BYTES]u8,
		view: [size_of([^]u8)]u8,
	},
}

Routine :: struct {
	offset: u32,
	size: u16,
	slots: u16,
	arity: u8,
	kind: u8,
	node_count: u16,
}

Node :: struct {
	a: u64,
	b: u32,
	target: u32,
	offset: u16,
	length: u16,
	begin: u16,
	first: u16,
	next: u16,
	parent: u16,
	arity: u16,
	op: u8,
	flags: u8,
}

Graph :: struct {
	routine: Routine,
	nodes: [^]Node,
	count: u32,
}

Decoded :: struct {
	status: u32,
	required: u32,
	graph: Graph,
}

Fields :: struct {
	bitness: u32,
	aaa: u32,
	z: u32,
	operand_size: u32,
	nesting_level: u32,
	Q: u32,
	W: u32,
	Rt: u32,
	rd: u32,
	rs1: u32,
	uimm: u32,
	vm: u32,
	wd: u32,
	word: u32,
	segment_reg: u16,
	lock: u8,
	osz: u8,
	asz: u8,
	rex: u8,
	rex2: u8,
	mod: u8,
	reg: u8,
	rm: u8,
	pp: u8,
	vl: u8,
	nd: u8,
	nf: u8,
	rep: u8,
	w: u8,
	evex_b: u8,
	mvex_sss: u8,
	mvex_eh: u8,
	scc: u8,
	branch_hint: u8,
	no_track: u8,
	vlen: u32,
	not_guest: u32,
	itstate: u32,
	stage_known: u32,
	stage_present: u32,
}

Segment :: struct {
	kind: u8,
	offset: u8,
	size: u8,
}

Decode_Info :: struct {
	operands: [MAX_OPERANDS]Operand_View,
	segments: [16]Segment,
	operand_count: u8,
	total_count: u8,
	segment_count: u8,
	width: u16,
	address_width: u16,
	stack_width: u16,
	fields: Fields,
}

Match :: struct {
	form: u16,
	size: u16,
	encoding: u16,
	fields: Fields,
}

Operand_Info :: struct {
	bits: u32,
	stride: u32,
	reg: u16,
	reg_class: u16,
	bank: u16,
	source: u16,
	count: u32,
	kind: u8,
	visibility: u8,
	access: u8,
	attributes: Detail,
	name: u16,
	slot: u16,
}

Memory_Info :: struct {
	order: Memory_Order,
	atomic_bytes: u32,
	alignment: u32,
	exclusive: u8,
	misalignable: u8,
	nontemporal: u8,
}

Access_Map :: struct {
	read: u16,
	write: u16,
	conditional_read: u16,
	conditional_write: u16,
	visible: u16,
	count: u8,
	visible_count: u8,
}

Map :: struct {
	space: u16,
	selector: u16,
	encodings: u16,
	rules: u16,
}

Constraint :: struct {
	arch: c.uint,
	error: c.uint,
	stage: c.uint,
	attached: c.uint,
	when_: Detail,
}

Escape_Info :: struct {
	arch: c.uint,
	code: c.uint,
	size: c.uint,
	space: c.uint,
	map_: c.uint,
	flags: c.uint,
	units: c.uint,
	mask: c.uint,
	next: c.uint,
	when_: Detail,
}

Register :: struct {
	bits: u32,
	number: u32,
	base: u16,
	offset: u16,
	arch: u8,
	reg_class: u8,
	file: u8,
	flags: u8,
}

Flags :: struct {
	read: u64,
	write: u64,
	tested: u64,
	set: u64,
	cleared: u64,
	undefined: u64,
	modified: u64,
	unspecified: u64,
	conditional_read: u64,
	conditional_write: u64,
}

Features :: struct {
	words: [FEATURE_WORDS]u64,
}

Encoding_Info :: struct {
	mask: u32,
	match: u32,
	should_mask: u32,
	should_match: u32,
	guard: Detail,
	attributes: Detail,
	first_slice: c.uint,
	slices: c.uint,
	modrm: c.uint,
	flags: c.uint,
}

Field_Slice :: struct {
	field: Detail,
	low: u8,
	shift: u8,
	width: u8,
	symbol: u16,
}

Candidate_List :: struct {
	first: u16,
	count: u8,
	direct: u8,
}

Opcode_Candidate :: struct {
	form: c.int,
	encoding: c.uint,
}

Syntax :: struct {
	count: c.uint,
	kind: Syntax_Kind,
	when_: Detail,
	key: [2]Detail,
	value: [2]Detail,
}

Detail_Info :: struct {
	kind: Detail_Kind,
	count: u32,
	number: u64,
	op: u16,
	x: Detail,
	y: Detail,
	z: Detail,
}

Pair :: struct {
	key: Detail,
	value: Detail,
}

Metadata :: struct {
	category: Detail,
	extension: Detail,
	tags: Detail,
	group: Detail,
	events: Detail,
}

Feature_Info :: struct {
	vendor: Detail,
	withdrawn: Detail,
	since: Chip,
}

Forms :: struct {
	first: u16,
	count: u16,
}

Template :: struct {
	encoding: Encoding_Info,
	map_: Map,
	operands: Access_Map,
}

Step :: struct {
	instruction: Instruction,
	operands: [^]Operand_View,
	count: u32,
	width: u32,
	address_width: u32,
	stack_width: u32,
	fields: Fields,
	total_count: u32,
}

Encode_Request :: struct {
	step: Step,
	mnemonic: Mnemonic,
	attributes: Detail,
	space: Space,
}

Encoded :: struct {
	bytes: [^]u8,
	capacity: c.size_t,
	size: c.size_t,
	form: u16,
	segment_count: u8,
	segments: [16]Segment,
}

Text :: struct {
	buffer: [^]c.char,
	capacity: c.size_t,
	size: c.size_t,
	token: Token_Sink,
	user: rawptr,
}

Context :: struct {
	arch: Architecture,
	chip: c.uint,
	bitness: c.uint,
	stack_width: c.uint,
	present: Features,
	known: Features,
	policies: u32,
	known_policies: u32,
	not_guest: c.uint,
	emulation8080: c.uint,
	thumb: c.uint,
	itstate: c.uint,
	custom: c.uint,
	frm: c.uint,
	vsew: c.uint,
	vlmul: c.uint,
	altfmt: c.uint,
	has_vtype: c.uint,
	vl: u64,
	vstart: u64,
	image_base: u64,
	has_address: u8,
	dialect: Detail,
	resolve: Resolver,
	decode: Decoder,
	encode: Encoder,
	format: Formatter,
	user: rawptr,
}

@(link_prefix = "Iroha", default_calling_convention = "c")
foreign lib {
	SymbolicForm :: proc(
		iform: c.int,
		query: ^Query,
		requested: [^]Location,
		count: u32,
		workspace: ^Workspace,
	) -> Function ---

	OutputLane :: proc(fn: ^Function, index: u32, lane: u32) -> Output ---

	EffectLane :: proc(fn: ^Function, index: u32, lane: u32) -> Memory_Effect ---

	@(link_name = "IrohaExpression")
	IrohaExpression :: proc(fn: ^Function, id: u32) -> Expression ---

	TableEntry :: proc(fn: ^Function, id: u32, lane: u32) -> u32 ---

	ExpressionType :: proc(fn: ^Function, id: u32) -> Type ---

	@(link_name = "IrohaInput")
	IrohaInput :: proc(fn: ^Function, index: u32) -> Location ---

	@(link_name = "IrohaRegion")
	IrohaRegion :: proc(fn: ^Function, region: u32) -> Region ---

	@(link_name = "IrohaCarry")
	IrohaCarry :: proc(fn: ^Function, region: u32, index: u32) -> Carry ---

	EvaluateSteps :: proc(fn: ^Function, eval: ^Evaluation, iterations: u64) -> u32 ---

	Evaluate :: proc(
		fn: ^Function,
		inputs: [^]Input,
		count: u32,
		slots: [^]Value,
		capacity: u32,
	) -> u32 ---

	EvaluateWith :: proc(
		fn: ^Function,
		inputs: [^]Input,
		count: u32,
		slots: [^]Value,
		capacity: u32,
		read: Reader,
		context_: rawptr,
	) -> u32 ---

	IR :: proc(inst: ^Instruction, nodes: [^]Node, capacity: u32) -> Decoded ---

	@(link_name = "IrohaRoutine")
	IrohaRoutine :: proc(id: u32, nodes: [^]Node, capacity: u32) -> Decoded ---

	ValidIR :: proc(graph: [^]Graph, capacity: u32) -> c.int ---

	EvaluateIR :: proc(graph: ^Graph, root: u32, values: [^]Value, capacity: u32) -> Value ---

	EvaluateLanes :: proc(
		op: Op,
		width: c.uint,
		out: [^]u64,
		x: [^]u64,
		y: [^]u64,
		count: u32,
	) -> c.int ---

	OperandMemory :: proc(step: ^Step, index: c.uint) -> Memory_Info ---

	@(link_name = "IrohaRegister")
	IrohaRegister :: proc(reg: u32) -> Register ---

	RegisterWidth :: proc(reg: u32) -> c.uint ---

	RegistersOverlap :: proc(left: u32, right: u32) -> c.int ---

	RegisterAlias :: proc(reg: u32, width: c.uint, offset: c.uint) -> Physical ---

	PromoteRegister :: proc(reg: u32, width: c.uint) -> Physical ---

	DemoteRegister :: proc(reg: u32, width: c.uint) -> Physical ---

	@(link_name = "IrohaFlags")
	IrohaFlags :: proc(inst: ^Instruction) -> Flags ---

	FlagsFor :: proc(inst: ^Instruction, scope: Flag_Scope, width: c.uint, count: u64) -> Flags ---

	FlagsSuppressed :: proc(inst: ^Instruction) -> c.int ---

	FlagState :: proc(flag: u64) -> Location ---

	Encoding :: proc(inst: ^Instruction, index: c.uint) -> Encoding_Info ---

	Slice :: proc(encoding: ^Encoding_Info, index: c.uint) -> Field_Slice ---

	WordCandidates :: proc(space: Space, word: u32) -> Candidate_List ---

	Candidates :: proc(
		space: Space,
		selector: c.uint,
		opcode: c.uint,
		fields: ^Fields,
	) -> Candidate_List ---

	Candidate :: proc(list: Candidate_List, index: c.uint) -> Opcode_Candidate ---

	Dialects :: proc(arch: c.uint) -> Detail ---

	DefaultDialect :: proc(arch: c.uint) -> Detail ---

	@(link_name = "IrohaSyntax")
	IrohaSyntax :: proc(inst: ^Instruction, index: c.uint) -> Syntax ---

	RegisterName :: proc(
		reg: u32,
		abi: c.int,
		buffer: [^]c.char,
		capacity: c.size_t,
	) -> c.size_t ---

	Pipeline :: proc(arch: c.uint, table: Table) -> Detail ---

	@(link_name = "IrohaDetail")
	IrohaDetail :: proc(id: Detail) -> Detail_Info ---

	Attributes :: proc(inst: ^Instruction) -> Detail ---

	@(link_name = "IrohaMetadata")
	IrohaMetadata :: proc(inst: ^Instruction) -> Metadata ---

	Item :: proc(id: Detail, index: c.uint) -> Pair ---

	@(link_name = "IrohaFeature")
	IrohaFeature :: proc(feature: Feature) -> Feature_Info ---

	ChipVendor :: proc(chip: Chip) -> Detail ---

	DetailName :: proc(id: Detail, buffer: [^]c.char, capacity: c.size_t) -> c.size_t ---

	SetChip :: proc(ctx: ^Context, chip: Chip, bitness: c.uint) -> Status ---

	SetFeature :: proc(ctx: ^Context, feature: Feature, value: u32) -> Status ---

	Supports :: proc(ctx: ^Context, iform: c.int) -> Truth ---

	Length :: proc(ctx: ^Context, text: [^]u8, length: c.size_t, size: [^]u16) -> Error ---

	Decode :: proc(
		ctx: ^Context,
		ea: u32,
		text: [^]u8,
		length: c.size_t,
		out: ^Instruction,
	) -> Error ---

	DecodeEx :: proc(
		ctx: ^Context,
		ea: u32,
		text: [^]u8,
		length: c.size_t,
		out: ^Instruction,
		info: ^Decode_Info,
	) -> Error ---

	DecodeStream :: proc(
		ctx: ^Context,
		ea: u32,
		text: [^]u8,
		length: c.size_t,
		out: [^]Instruction,
		capacity: c.size_t,
		count: [^]c.size_t,
	) -> Error ---

	DecodedStep :: proc(inst: ^Instruction, info: ^Decode_Info) -> Step ---

	ReadField :: proc(step: ^Step, symbol: Symbol, value: [^]u64) -> c.int ---

	Encode :: proc(ctx: ^Context, request: ^Encode_Request, out: ^Encoded) -> Error ---

	Format :: proc(ctx: ^Context, step: ^Step, out: ^Text) -> Error ---

	FormatOperand :: proc(ctx: ^Context, step: ^Step, index: c.uint, out: ^Text) -> Error ---

	WriteToken :: proc(out: ^Text, kind: Token, text: [^]c.char, length: c.size_t) -> Error ---

	Bytes :: proc(inst: ^Instruction) -> [^]u8 ---

	@(link_name = "IrohaMnemonic")
	IrohaMnemonic :: proc(inst: ^Instruction) -> Mnemonic ---

	MnemonicName :: proc(mnemonic: Mnemonic, buffer: [^]c.char, capacity: c.size_t) -> c.size_t ---

	@(link_name = "IrohaForms")
	IrohaForms :: proc(mnemonic: Mnemonic) -> Forms ---

	BaseForm :: proc(inst: ^Instruction) -> c.int ---

	SelectForm :: proc(form: c.int, encoding: c.uint, fields: ^Fields) -> c.int ---

	EncodingIndex :: proc(inst: ^Instruction) -> c.uint ---

	@(link_name = "IrohaTemplate")
	IrohaTemplate :: proc(inst: ^Instruction) -> Template ---

	Access :: proc(inst: ^Instruction) -> Access_Map ---

	Operand :: proc(inst: ^Instruction, index: c.uint, width: c.uint) -> Operand_Info ---

	OperandType :: proc(inst: ^Instruction, index: c.uint, width: c.uint) -> Type ---

	DecodedType :: proc(step: ^Step, index: c.uint) -> Type ---

	OperandIndex :: proc(inst: ^Instruction, visible: c.uint) -> c.int ---

	@(link_name = "IrohaMap")
	IrohaMap :: proc(inst: ^Instruction, encoding: c.uint) -> Map ---

	Rule :: proc(inst: ^Instruction, encoding: c.uint, index: c.uint) -> Reject ---

	@(link_name = "IrohaConstraint")
	IrohaConstraint :: proc(rule: Reject) -> Constraint ---

	@(link_name = "IrohaEscape")
	IrohaEscape :: proc(id: Escape) -> Escape_Info ---

	ErrorFlags :: proc(arch: c.uint, error: Error) -> c.uint ---

	Symbolic :: proc(
		steps: [^]Step,
		length: u32,
		query: ^Query,
		requested: [^]Location,
		count: u32,
		workspace: ^Workspace,
	) -> Function ---

	Stages :: proc(step: ^Step) -> u32 ---

	SymbolicStage :: proc(
		step: ^Step,
		stage: c.uint,
		query: ^Query,
		requested: [^]Location,
		count: u32,
		workspace: ^Workspace,
	) -> Function ---

	Prefixes :: proc(
		ctx: ^Context,
		inst: ^Instruction,
		info: ^Decode_Info,
		uses: [^]Prefix_Use,
		capacity: c.uint,
	) -> c.uint ---
}

IrohaSource :: proc(index: u32) -> Location {
	location := Location{u32(Location_Kind.SOURCE), index, 0}
	return location
}

Destination :: proc(index: u32) -> Location {
	location := Location{u32(Location_Kind.DESTINATION), index, 0}
	return location
}

State :: proc(symbol: u32) -> Location {
	location := Location{u32(Location_Kind.STATE), symbol, 0}
	return location
}

Field :: proc(step: u32, symbol: u32) -> Location {
	location := Location{u32(Location_Kind.FIELD), step * u32(Symbol.SYMBOL_COUNT) + symbol, 0}
	return location
}

IrohaPhysical :: proc(reg: u32) -> Location {
	location := Location{u32(Location_Kind.REGISTER), reg, 0}
	return location
}

Address :: proc(operand: u32) -> Location {
	location := Location{u32(Location_Kind.ADDRESS), operand, 0}
	return location
}

Member :: proc(operand: u32, symbol: u32) -> Location {
	location := Location{0, 0, 0}
	if symbol < u32(Symbol.SYMBOL_COUNT) && operand <= (max(u32) - symbol) / u32(Symbol.SYMBOL_COUNT) {
		location.kind = u32(Location_Kind.MEMBER)
		location.index = operand * u32(Symbol.SYMBOL_COUNT) + symbol
	}
	return location
}

Memory :: proc(effect: u32) -> Location {
	location := Location{u32(Location_Kind.MEMORY), effect, 0}
	return location
}

Fault :: proc(effect: u32) -> Location {
	location := Location{u32(Location_Kind.FAULT), effect, 0}
	return location
}

Lane :: proc(location: Location, lane: u32) -> Location {
	location := location
	location.lane = lane
	return location
}

IrohaOutput :: proc(fn: ^Function, index: u32) -> Output {
	return OutputLane(fn, index, 0)
}

Effect :: proc(fn: ^Function, index: u32) -> Memory_Effect {
	return EffectLane(fn, index, 0)
}
