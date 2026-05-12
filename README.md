Tate Prodigalidad
CMSC 430
Project 4 Documentation

Approach
For this project, I began with the functional compiler from Project 2 and extended it to support complete semantic analysis. My primary goal was to ensure that the compiler correctly detects and reports semantic errors such as type mismatches, undeclared identifiers, illegal narrowing conversions, and invalid list or fold operations.

I first integrated the symbol table management through Symbols<Types> for both scalar and list identifiers. Then I implemented all type-checking helper functions in types.cc, including checkAssignment, checkArithmetic, checkLogical, checkRelational, and specialized list-handling routines.

Next, I expanded the grammar in parser.y to perform semantic checking directly during parsing. Each declaration, expression, and statement invokes the appropriate validation routine to confirm type compatibility. For lists and folds, I ensured that all elements have uniform types and that folds operate only on numeric lists.

The final stage was implementing the error-reporting logic in listing.cc. I modified the compiler so that semantic errors are printed after their corresponding source line, matching the expected output format for all test cases. Once all components were integrated, I ran the entire suite of semantic test programs (semantic01.txt – semantic19.txt) to confirm correct diagnostics and totals.

Test Plan
Each test case verifies a particular aspect of the compiler’s semantic analysis. The following table summarizes the focus of each test, the expected behavior, and space for screenshots of the compiler output.
Test Case	Description / What It Tests	Expected Result	Screenshot
Valid1.txt	Basic function declaration and structure

	Compiled successfully	 
Valid2.txt	Variable declarations and arithmetic operations	Compiled successfully	 
Valid3.txt	Conditional statements and relational checks	Compiled successfully	 
semantic1.txt	Basic assignment type checking	Reports mismatch if incompatible	 
semantic2.txt	Duplicate variable declaration	Duplicate Scalar error	 
semantic3.txt	Undeclared identifier usage	Undeclared Scalar error	 
semantic4.txt	Real → integer narrowing	Illegal Narrowing error	 
semantic5.txt	Character type validation	Type Mismatch on character use	 
semantic6.txt	Relational operators on mixed types	Relational Type Mismatch	 
semantic7.txt	Logical AND/OR with non-boolean	Boolean Type Required	 
semantic8.txt	List element type consistency	List Element Types Do Not Match	 
semantic9.txt	List declaration vs content type	List Type Does Not Match Element Types	 
semantic10.txt	List index type validation	List Index Must Be Integer	 
semantic11.txt	Fold on non-numeric list	Fold Requires A Numeric List	 
semantic12.txt	When statement type match	When Types Mismatch	 
semantic13.txt	If/ElseIf/Else consistency	If-Elsif-Else Type Mismatch	 
semantic14.txt	Multiple scalars and lists	All types consistent (no error)	 
semantic15.txt	Nested control flow	Valid type propagation	 
semantic16.txt	Multiple functions and returns	Function Return Type Mismatch if any	 
semantic17.txt	Edge case fold and list mix	Proper numeric list validation	 
semantic18.txt	Complex nested conditions	Correct boolean evaluation	 
semantic19.txt	Multiple semantic errors combined	7 semantic errors reported, output matches spec	 

Lessons Learned
This project reinforced the importance of integrating semantic analysis with the syntactic structure of a compiler. I learned to propagate types through grammar rules and to maintain clear distinctions between scalar and list identifiers using separate symbol tables.

Implementing error-deferral in listing.cc highlighted how output ordering affects readability and correctness. Moving error printing after the source line not only satisfied project expectations but also improved debugging clarity.

I also gained insight into type propagation and error recovery in semantic checking. By ensuring each function returned a valid Types value, the compiler remained resilient even when encountering multiple errors in a single file.

If expanded further, I would add more advanced diagnostics, such as reporting inferred types for undeclared variables or improving precision in mixed real/integer expressions to make the compiler more user-friendly and instructive.
