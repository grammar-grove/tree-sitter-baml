(class_body
  (function_declaration
    name: (identifier) @name) @definition.method)

(function_declaration
  name: (identifier) @name) @definition.function

(template_string_declaration
  name: (identifier) @name) @definition.function

(class_declaration
  name: (identifier) @name) @definition.class

(enum_declaration
  name: (identifier) @name) @definition.class

(interface_declaration
  name: (identifier) @name) @definition.interface

(type_alias_declaration
  name: (identifier) @name) @definition.type

(client_declaration
  name: (identifier) @name) @definition.constant

(generator_declaration
  name: (identifier) @name) @definition.constant

(retry_policy_declaration
  name: (identifier) @name) @definition.constant

(call_expression
  function: (identifier) @name) @reference.call

(call_expression
  function: (member_expression
    property: (property_identifier) @name)) @reference.call

(tagged_template_expression
  tag: (identifier) @name) @reference.call

(constructor_expression
  type: (identifier) @name) @reference.class

(implements_block
  interface: (type_path
    (identifier) @name)) @reference.implementation
