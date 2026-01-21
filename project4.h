#ifndef __PARSER_H__
#define __PARSER_H__

#include <string>
#include "lexer.h"
using namespace std;

/**
 * Recursive descent parser for a simple programming language
 * Implements top-down parsing with predictive parsing techniques
 * Works in conjunction with lexer to build intermediate representation
 */
class Parser {
  public:
    /**
     * Entry point for parsing - processes entire program structure
     * Expected grammar: variable section followed by program body
     */
    void program();
    
  private:
    /**
     * Consumes and validates next token matches expected type
     * @param expected_type The token type that must appear next
     * @return The consumed token
     * @throws Parse error if token doesn't match expectation
     */
    Token expect(TokenType expected_type);
    
    void var_section();
    void id_list();
    void body();
    void stmt_list();
    void stmt();
    
    /**
     * Processes assignment statements and generates corresponding instruction nodes
     * @return Pointer to generated instruction node for the assignment
     */
    struct InstructionNode * assign_stmt();
    
    /**
     * Handles expression parsing with instruction node context
     * @param b Instruction node to associate with the expression result
     */
    void expr(struct InstructionNode * b);
    
    /**
     * Processes primary expressions (variables, constants) with additional context
     * @param b Instruction node for expression context
     * @param a Integer parameter for expression handling (likely for addressing or indexing)
     */
    void primary(struct InstructionNode * b, int a);
    
    /**
     * Parses and returns operator precedence or type
     * @return Integer code representing the parsed operator
     */
    int op();
    
    void output_stmt();
    void input_stmt();
    void while_stmt();
    void if_stmt();
    
    /**
     * Evaluates conditional expressions for control flow statements
     * @param a Instruction node to store the condition evaluation logic
     */
    void condition(struct InstructionNode * a);
    
    /**
     * Parses relational operators (==, !=, <, >, etc.)
     * @return Integer code identifying the specific relational operator
     */
    int relop();
    
    void switch_stmt();
    void for_stmt();
    
    /**
     * Processes case statements within switch constructs
     * @param sk Switch key/variable being matched against
     * @param a Instruction node for case handling logic
     */
    void case_list(std::string sk, struct InstructionNode * a);
    
    /**
     * Handles individual case statement parsing
     * @param sk2 Case value identifier or expression
     * @param a Instruction node for this specific case's instructions
     */
    void case_s(std::string sk2, struct InstructionNode * a);
    
    void default_case();
    void input_s();
    void num_list(); 
};
#endif