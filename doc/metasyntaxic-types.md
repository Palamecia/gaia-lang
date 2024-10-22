# Types méta-syntaxiques de Gaïa (base de travail)

> Schéma reconstruit à partir de `specification.md` et de tes arbitrages. Les noms et champs marqués comme conventionnels restent à figer dans la spec des macros.

## 1. Conventions retenues

* `Symbol` : atome lexical brut (jeton du lexer).
* `Identifier` : `symbol: Symbol` + `annotations: Annotation[]`.
* `Type` : type méta-syntaxique opaque utilisable dans les champs AST et retourné par `typeof(...)`.
* `MetaType` : type méta-syntaxique opaque permettant une représentation abstraire d'un type méta-syntaxique dans l'AST.
* `Expression` : union maîtresse (`enum struct`) -> sous-unions de famille -> feuilles `struct`.
* Opérations unaires, binaires (comparaisons et affectations incluses) et postfixes : factorisées par un `enum` d'opérateur.
* `export` et `export "C"` : portés par un attribut `ExportMode` sur les déclarations, au même titre que `Visibility`.
* Fonctions libres vs méthodes : séparées par la présence et le contexte de `self`.
* `T[]` sert ici de notation de liste.

## 2. Noyau transversal

    struct Annotation {
        symbol: Symbol;
        arguments: Symbol[];
    }

    struct Identifier {
        symbol: Symbol;
        annotations: Annotation[];
    }

    struct QualifiedName {
        segments: QualifiedSegment[];
        annotations: Annotation[];
    }

    struct QualifiedSegment {
        name: Identifier;
        generic_args: GenericArgument[];
    }

    enum struct GenericArgument {
        Type(Type),
        Value(Expression)
    }

    enum struct GenericParameter {
        Type {
            name: Identifier;
            constraint: Expression[];
            default_type: Type[];
        },
        Value {
            name: Identifier;
            value_type: Type;
            default_value: Expression[];
        },
        Variadic {
            name: Identifier;
            constraint: Expression[];
        }
    }

    struct Parameter {
        name: Identifier;
        param_type: Type;
        is_mut: Bool;
        is_move: Bool;
        default_value: Expression[];
        annotations: Annotation[];
    }

    enum SelfKind {
        Shared,
        Mut,
        Move
    }

    enum struct Visibility {
        Private,
        Public,
        Sub,
        Types(Type[])
    }

    enum ExportMode {
        None,
        Module,
        CAbi
    }

    struct Block {
        statements: Statement[];
    }

## 3. Opérateurs

    enum UnaryOperator {
        Plus,
        Minus,
        LogicalNot,
        BitwiseNot,
        Dereference,
        AddressOf,
        AddressOfMut,
        PrefixIncrement,
        PrefixDecrement,
        Move
    }

    enum PostfixOperator {
        Increment,
        Decrement,
        TupleExpand
    }

    enum BinaryOperator {
        Add,
        Sub,
        Mul,
        Div,
        Mod,
        Shl,
        Shr,
        BitAnd,
        BitXor,
        BitOr,
        LogicalAnd,
        LogicalOr,
        NullCoalesce,
        Equal,
        NotEqual,
        Less,
        LessEqual,
        Greater,
        GreaterEqual,
        ThreeWayCompare,
        Assign,
        AddAssign,
        SubAssign,
        MulAssign,
        DivAssign,
        ModAssign,
        BitAndAssign,
        BitOrAssign,
        BitXorAssign,
        ShlAssign,
        ShrAssign
    }

## 4. `Expression`

    enum struct Expression {
        Literal(LiteralExpression),
        Identifier(Identifier),
        Qualified(QualifiedName),
        Unary(UnaryExpression),
        Postfix(PostfixExpression),
        Binary(BinaryExpression),
        Access(AccessExpression),
        Call(CallExpression),
        Construction(ConstructionExpression),
        Conversion(CastExpression),
        Conditional(TernaryExpression),
        Range(RangeExpression),
        Allocation(AllocationExpression),
        Error(ErrorExpression),
        Lambda(LambdaExpression),
        Requires(RequiresExpression),
        Fold(FoldExpression)
    }

    struct UnaryExpression {
        operator: UnaryOperator;
        operand: Expression;
        annotations: Annotation[];
    }

    struct PostfixExpression {
        operator: PostfixOperator;
        operand: Expression;
        annotations: Annotation[];
    }

    struct BinaryExpression {
        operator: BinaryOperator;
        lhs: Expression;
        rhs: Expression;
        annotations: Annotation[];
    }

### 4.1 Littéraux

    enum struct LiteralExpression {
        Integer(IntegerLiteral),
        Float(FloatLiteral),
        Bool(BoolLiteral),
        Char(CharLiteral),
        String(StringLiteral),
        RawString(RawStringLiteral),
        Null,
        Array(ArrayLiteral),
        Tuple(TupleLiteral)
    }

    struct IntegerLiteral {
        raw: Symbol;
        suffix: Symbol[];
        annotations: Annotation[];
    }

    struct FloatLiteral {
        raw: Symbol;
        suffix: Symbol[];
        annotations: Annotation[];
    }

    struct BoolLiteral {
        value: Bool;
        annotations: Annotation[];
    }

    struct CharLiteral {
        raw: Symbol;
        encoding: Symbol[];
        annotations: Annotation[];
    }

    struct StringLiteral {
        raw: Symbol;
        encoding: Symbol[];
        annotations: Annotation[];
    }

    struct RawStringLiteral {
        raw: Symbol;
        encoding: Symbol[];
        annotations: Annotation[];
    }

    struct ArrayLiteral {
        element_type: Type[];
        elements: Expression[];
        annotations: Annotation[];
    }

    struct TupleLiteral {
        elements: Expression[];
        annotations: Annotation[];
    }

### 4.2 Accès, appels, construction, conversion, condition, intervalles

    enum struct AccessExpression {
        Member(MemberAccessExpression),
        Arrow(ArrowAccessExpression),
        OptionalMember(OptionalMemberAccessExpression),
        QualifiedMember(QualifiedMemberAccessExpression),
        MemberPointer(MemberPointerAccessExpression),
        ArrowMemberPointer(ArrowMemberPointerAccessExpression),
        TupleIndex(TupleIndexExpression)
    }

    struct MemberAccessExpression {
        target: Expression;
        member: Identifier;
        annotations: Annotation[];
    }

    struct ArrowAccessExpression {
        target: Expression;
        member: Identifier;
        annotations: Annotation[];
    }

    struct OptionalMemberAccessExpression {
        target: Expression;
        member: Identifier;
        annotations: Annotation[];
    }

    struct QualifiedMemberAccessExpression {
        target: Expression;
        qualifier: QualifiedName;
        member: Identifier;
        annotations: Annotation[];
    }

    struct MemberPointerAccessExpression {
        target: Expression;
        member_ptr: Expression;
        annotations: Annotation[];
    }

    struct ArrowMemberPointerAccessExpression {
        target: Expression;
        member_ptr: Expression;
        annotations: Annotation[];
    }

    struct TupleIndexExpression {
        target: Expression;
        index: Symbol;
        annotations: Annotation[];
    }

    enum struct CallExpression {
        Function(FunctionCallExpression),
        Index(IndexExpression)
    }

    struct FunctionCallExpression {
        callee: Expression;
        generic_args: GenericArgument[];
        arguments: Expression[];
        annotations: Annotation[];
    }

    struct IndexExpression {
        target: Expression;
        arguments: Expression[];
        annotations: Annotation[];
    }

    enum struct ConstructionExpression {
        Struct(StructConstructionExpression),
        Tuple(TupleConstructionExpression)
    }

    struct StructConstructionExpression {
        target_type: Type;
        fields: FieldInit[];
        annotations: Annotation[];
    }

    struct FieldInit {
        name: Identifier;
        value: Expression;
        annotations: Annotation[];
    }

    struct TupleConstructionExpression {
        target_type: Type;
        elements: Expression[];
        annotations: Annotation[];
    }

    struct CastExpression {
        value: Expression;
        target_type: Type;
        annotations: Annotation[];
    }

    struct TernaryExpression {
        condition: Expression;
        then_expr: Expression;
        else_expr: Expression;
        annotations: Annotation[];
    }

    enum RangeKind {
        Exclusive,
        Inclusive
    }

    struct RangeExpression {
        kind: RangeKind;
        start: Expression;
        end: Expression;
        annotations: Annotation[];
    }

### 4.3 Allocation, erreurs, lambdas, `requires`, fold

    enum struct AllocationExpression {
        NewObject {
            storage: Expression[];
            target_type: Type;
            arguments: Expression[];
        },
        NewArray {
            storage: Expression[];
            element_type: Type;
            size: Expression;
        },
        NewArrayInit {
            storage: Expression[];
            element_type: Type;
            elements: Expression[];
        }
    }

    enum struct ErrorExpression {
        Try(Expression),
        Catch {
            expr: Expression;
            clauses: CatchClause[];
        },
        TryCatch {
            body: Block;
            clauses: CatchClause[];
        }
    }

    struct CatchClause {
        binding: Identifier;
        exception_type: Type[];
        body: Block;
        annotations: Annotation[];
    }

    struct LambdaExpression {
        captures: CaptureItem[];
        parameters: Parameter[];
        return_type: Type[];
        throw_types: Type[];
        body: Block;
        annotations: Annotation[];
    }

    enum struct CaptureItem {
        AllByRef,
        AllByValue,
        ByRef(Identifier),
        ByValue(Identifier),
        ByMutValue(Identifier),
        Typed {
            captured_type: Type;
            is_mut: Bool;
        }
    }

    struct RequiresExpression {
        parameters: Parameter[];
        requirements: Requirement[];
        annotations: Annotation[];
    }

    enum struct Requirement {
        Expr {
            expr: Expression;
            constraint: Expression[];
        },
        AssociatedType(QualifiedName),
        MethodSignature {
            owner: Type;
            name: Identifier;
            self_kind: SelfKind;
            parameters: Parameter[];
            return_type: Type[];
            throw_types: Type[];
        }
    }

    enum FoldKind {
        UnaryLeft,
        UnaryRight,
        BinaryLeft,
        BinaryRight
    }

    struct FoldExpression {
        kind: FoldKind;
        operator: BinaryOperator;
        pack: Expression;
        init: Expression[];
        annotations: Annotation[];
    }

## 5. `Statement`

    enum struct Statement {
        Declaration(Declaration),
        Expression(Expression),
        Block(Block),
        Branch(BranchStatement),
        Loop(LoopStatement),
        Jump(JumpStatement),
        Deallocation(DeallocationStatement),
        BaseInit(BaseInitStatement)
    }

    enum struct BranchStatement {
        If(IfStatement),
        ConstIf(ConstIfStatement),
        Switch(SwitchStatement),
        Match(MatchStatement)
    }

    struct IfStatement {
        condition: Expression;
        then_block: Block;
        else_branch: Statement[];
        annotations: Annotation[];
    }

    struct ConstIfStatement {
        condition: Expression;
        then_block: Block;
        else_branch: Statement[];
        annotations: Annotation[];
    }

    struct SwitchStatement {
        label: Identifier[];
        value: Expression;
        cases: SwitchCase[];
        annotations: Annotation[];
    }

    struct SwitchCase {
        patterns: Pattern[];
        is_default: Bool;
        statements: Statement[];
        annotations: Annotation[];
    }

    struct MatchStatement {
        value: Expression;
        arms: MatchArm[];
    }

    struct MatchArm {
        pattern: Pattern;
        body: Block;
        annotations: Annotation[];
    }

    enum struct LoopStatement {
        While {
            label: Identifier[];
            condition: Expression;
            body: Block;
            annotations: Annotation[];
        },
        DoWhile {
            label: Identifier[];
            body: Block;
            condition: Expression;
            annotations: Annotation[];
        },
        For {
            label: Identifier[];
            init: Statement[];
            condition: Expression[];
            step: Expression[];
            body: Block;
            annotations: Annotation[];
        },
        ForIn {
            label: Identifier[];
            binding: Identifier;
            binding_type: Type[];
            is_mut: Bool;
            iterable: Expression;
            body: Block;
            annotations: Annotation[];
        }
    }

    enum struct JumpStatement {
        Break(Identifier[]),
        Continue(Identifier[]),
        Return(Expression[]),
        Throw(Expression),
        Rethrow
    }

    enum DeallocationKind {
        DeleteObject,
        DeleteArray,
        DestroyObject,
        DestroyArray
    }

    struct DeallocationStatement {
        kind: DeallocationKind;
        target: Expression;
        annotations: Annotation[];
    }

    struct BaseInitStatement {
        base_type: Type;
        arguments: Expression[];
        annotations: Annotation[];
    }

## 6. `Declaration`

    enum struct Declaration {
        Variable(VariableDeclaration),
        Function(FunctionDeclaration),
        Method(MethodDeclaration),
        TypeDecl(TypeDeclaration),
        Generic(GenericDeclaration),
        Scope(ScopeDeclaration),
        Import(ImportDeclaration),
        Macro(MacroDeclaration)
    }

### 6.1 Variables, constantes, statiques

    enum struct VariableDeclaration {
        Let {
            name: Identifier;
            var_type: Type[];
            is_mut: Bool;
            initializer: Expression;
            annotations: Annotation[];
        },
        Destructure {
            bindings: DestructureBinding[];
            initializer: Expression;
            annotations: Annotation[];
        },
        Static {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            var_type: Type[];
            initializer: Expression[];
            annotations: Annotation[];
        },
        Const {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            const_type: Type[];
            initializer: Expression;
            annotations: Annotation[];
        }
    }

    struct DestructureBinding {
        name: Identifier;
        binding_type: Type[];
        is_mut: Bool;
        is_rest: Bool;
        annotations: Annotation[];
    }

### 6.2 Fonctions libres vs méthodes

    struct FunctionDeclaration {
        visibility: Visibility;
        export_mode: ExportMode;
        name: Identifier;
        generic_params: GenericParameter[];
        parameters: Parameter[];
        return_type: Type[];
        throw_types: Type[];
        requires_clauses: Expression[];
        is_const: Bool;
        body: Block[];
        annotations: Annotation[];
    }

    enum struct MethodDeclaration {
        Instance(InstanceMethodDeclaration),
        Static(StaticMethodDeclaration),
        Init(InitDeclaration),
        Deinit(DeinitDeclaration),
        Operator(OperatorMethodDeclaration),
        BaseInitImport(BaseInitImportDeclaration)
        annotations: Annotation[];
    }

    struct InstanceMethodDeclaration {
        visibility: Visibility;
        name: Identifier;
        generic_params: GenericParameter[];
        self_kind: SelfKind;
        parameters: Parameter[];
        return_type: Type[];
        throw_types: Type[];
        requires_clauses: Expression[];
        is_const: Bool;
        is_virtual: Bool;
        is_override: Bool;
        is_final: Bool;
        is_deleted: Bool;
        body: Block[];
        annotations: Annotation[];
    }

    struct StaticMethodDeclaration {
        visibility: Visibility;
        name: Identifier;
        generic_params: GenericParameter[];
        parameters: Parameter[];
        return_type: Type[];
        throw_types: Type[];
        requires_clauses: Expression[];
        is_const: Bool;
        is_deleted: Bool;
        body: Block[];
        annotations: Annotation[];
    }

    struct InitDeclaration {
        visibility: Visibility;
        self_kind: SelfKind;
        parameters: Parameter[];
        throw_types: Type[];
        requires_clauses: Expression[];
        is_implicit: Bool;
        is_const: Bool;
        is_deleted: Bool;
        body: Block[];
        annotations: Annotation[];
    }

    struct DeinitDeclaration {
        visibility: Visibility;
        self_kind: SelfKind;
        is_const: Bool;
        is_deleted: Bool;
        body: Block[];
        annotations: Annotation[];
    }

    enum OperatorFixity {
        Prefix,
        Infix,
        Postfix
    }

    struct OperatorMethodDeclaration {
        visibility: Visibility;
        fixity: OperatorFixity;
        symbol: Symbol;
        generic_params: GenericParameter[];
        self_kind: SelfKind;
        parameters: Parameter[];
        return_type: Type[];
        throw_types: Type[];
        requires_clauses: Expression[];
        is_const: Bool;
        is_deleted: Bool;
        body: Block[];
        annotations: Annotation[];
    }

    struct BaseInitImportDeclaration {
        visibility: Visibility;
        base_type: Type;
        parameters: Parameter[];
        has_signature: Bool;
        annotations: Annotation[];
    }

### 6.3 Types, génériques, portées, imports, macros

    enum struct TypeDeclaration {
        Class {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            requires_clauses: Expression[];
            is_virtual: Bool;
            is_final: Bool;
            bases: BaseClassSpec[];
            attributes: AttributeDeclaration[];
            members: Declaration[];
            annotations: Annotation[];
        },
        Struct {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            requires_clauses: Expression[];
            fields: AttributeDeclaration[];
            annotations: Annotation[];
        },
        Enum {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            is_implicit: Bool;
            underlying_type: Type[];
            members: EnumMember[];
            annotations: Annotation[];
        },
        EnumStruct {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            requires_clauses: Expression[];
            is_implicit: Bool;
            variants: EnumVariant[];
            annotations: Annotation[];
        },
        Alias {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            requires_clauses: Expression[];
            aliased_type: Type;
            annotations: Annotation[];
        }
    }

    struct BaseClassSpec {
        visibility: Visibility;
        is_virtual: Bool;
        base_type: Type;
        annotations: Annotation[];
    }

    struct AttributeDeclaration {
        visibility: Visibility;
        name: Identifier;
        attr_type: Type;
        initializer: Expression[];
        annotations: Annotation[];
    }

    struct EnumMember {
        name: Identifier;
        value: Expression[];
        annotations: Annotation[];
    }

    enum struct EnumVariant {
        Unit(Identifier),
        Tuple {
            name: Identifier;
            elements: Type[];
            annotations: Annotation[];
        },
        Struct {
            name: Identifier;
            fields: AttributeDeclaration[];
            annotations: Annotation[];
        }
    }

    enum struct GenericDeclaration {
        Concept {
            visibility: Visibility;
            export_mode: ExportMode;
            name: Identifier;
            generic_params: GenericParameter[];
            expr: Expression;
            annotations: Annotation[];
        },
        Specialize {
            target: QualifiedName;
            generic_args: GenericArgument[];
            declaration: Declaration;
            annotations: Annotation[];
        }
    }

    enum struct ScopeDeclaration {
        Module {
            name: Identifier;
            declarations: Declaration[];
            annotations: Annotation[];
        },
        Namespace {
            export_mode: ExportMode;
            name: Identifier;
            declarations: Declaration[];
            annotations: Annotation[];
        },
        Extend {
            generic_params: GenericParameter[];
            target_type: Type[];
            requires_clauses: Expression[];
            members: Declaration[];
            annotations: Annotation[];
        }
    }

    enum struct ImportDeclaration {
        Module {
            export_mode: ExportMode;
            path: QualifiedName;
            annotations: Annotation[];
        },
        Fragment {
            export_mode: ExportMode;
            path: QualifiedName;
            annotations: Annotation[];
        },
        NativeHeader {
            language: Symbol;
            header: Symbol;
            is_system: Bool;
            annotations: Annotation[];
        },
        NativeModule {
            language: Symbol;
            name: QualifiedName;
            annotations: Annotation[];
        },
        NativeInline {
            language: Symbol;
            source: Symbol;
            annotations: Annotation[];
        }
    }

    struct MacroParameter {
        name: Identifier;
        param_type: MetaType;
    }

    struct MacroDeclaration {
        visibility: Visibility;
        export_mode: ExportMode;
        name: Identifier;
        parameters: MacroParameter[];
        return_type: MetaType;
        body: Block;
        annotations: Annotation[];
    }

## 7. `Pattern`

    enum struct Pattern {
        Wildcard,
        Literal(LiteralExpression),
        Range {
            kind: RangeKind;
            start: Expression;
            end: Expression;
        },
        Or(Pattern[]),
        Variant {
            name: QualifiedName;
            payload: VariantPatternPayload;
        }
    }

    enum struct VariantPatternPayload {
        None,
        Tuple(TuplePatternItem[]),
        Struct(StructPatternField[])
    }

    struct TuplePatternItem {
        binding: Identifier[];
        is_mut: Bool;
        is_wildcard: Bool;
        is_rest: Bool;
        annotations: Annotation[];
    }

    struct StructPatternField {
        field: Identifier;
        local: Identifier[];
        is_mut: Bool;
        is_rest: Bool;
        annotations: Annotation[];
    }
