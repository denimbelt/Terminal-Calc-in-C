#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

typedef enum{
  ADDITION,
  SUBTRACTION,
  MULTIPLICATION,
  DIVISION,
  END
}Operator;

union S{
  struct {
    union S* a;
    union S* b;
    char op;
  };

  int con;
};

struct powers{
  int leftPower;
  int rightPower;
};

struct lex{
  char* tokens;
  int   index;
  int   size;
};

typedef union  S      S;
typedef struct powers powers;
typedef struct lex    lex;

char next(lex* l){
  char output = l->tokens[l->index];
  l->index++;
  return output;
}

char peek(lex* l){
  return l->tokens[l->index];
}

bool isNumber(char c){
  int x = c -'0';
  if((x > -1)&&( x < 10)){
    return true;
  }
  else{
    return false;
  }
}

int concatenateNumbers(lex* l){
  double output = 0;
  int    digits = 1;
  while(isNumber(peek(l))){
    
    int x   = next(l)-'0';
    output += x * pow(10, -1 * digits);
    digits++;
  }
  
  return output * pow(10, digits-1);
}

char identifyOperator(char c){
  if(c == '*'){
    return '*';
  }
  else if (c == '+'){
    return '+';
  }
  else if (c == '-'){
    return '-';
  }
  else if (c == '/'){
    return '/';
  }
  else if (c == '$'){
    return '$';
  }

} 

powers identifyPower(char op){
  powers output;
  if((op == '+') || (op == '-')){
    output.leftPower  = 1;
    output.rightPower = 2;
  }
  if ((op == '*') || (op == '/')){
    output.leftPower  = 3;
    output.rightPower = 4;
  }
  return output;
}



lex lexer(char s[], int length){
  lex output;
 
  output.index  = 0;
  output.size   = 1;
  output.tokens = (char*)calloc(sizeof(char) * output.size, 1);
  int i = 0;
  char op = identifyOperator(s[i]);

  do{
    output.tokens[output.size-1] = s[i]; 
    ++output.size;
    output.tokens                = realloc(output.tokens, sizeof(char) * output.size);

    ++i;
    op = identifyOperator(s[i]);  
  } while(isNumber(s[i]) || op=='*' || op=='+' || op=='-' || op== '/');
 
  output.tokens[output.size-1] = '$';
  printf("TOKENS: %s\n", output.tokens); 
  printf("SIZE  : %d\n", output.size);
  return output;  
}

S* parse(lex* l, int minPower){
  int counter = 2; 
  S* mem   = (S*)malloc(sizeof(S)*counter);
  mem[counter-1].con = concatenateNumbers(l);
  bool val = false;
  while(1){
    val = true;
    char op = identifyOperator(peek(l));
    

    if (op == '$'){
      break;
    }
    powers opPower = identifyPower(op);
    
    if (opPower.rightPower < minPower){
      
      break;
    }
    
    
    next(l);
    counter++;
    mem = realloc(mem,sizeof(S)*counter);
    mem[counter-1].a  = &mem[counter-2];
    mem[counter-1].b  = parse(l, opPower.leftPower); 
    mem[counter-1].op = op;

  }

  if(!val){
    mem[0].con = mem[1].con; 
  }
  
  mem[0].a  = mem[counter-1].a;
  mem[0].b  = mem[counter-1].b;
  mem[0].op = mem[counter-1].op;
   
  
  return mem;
}
void printTree(S* expr){
  
  if (expr->op == '+'){
    printf(" (+");
    printTree(expr->a); 
    printTree(expr->b);
    printf(")");
  }else if (expr->op == '-'){
    printf(" (-");
    printTree(expr->a); 
    printTree(expr->b);
    printf(")");
 
  }else if (expr->op == '*'){
    printf(" (*");
    printTree(expr->a); 
    printTree(expr->b);
    printf(")");

  }else if (expr->op == '/'){
    printf(" (/");
    printTree(expr->a); 
    printTree(expr->b);
    printf(")");
 
  }else{
    printf(" %d", expr->con);
  }
}
int operate(S* expr){ 
  if (expr->op == '+'){
    int a = operate(expr->a);
    int b = operate(expr->b);
    return a + b;
  }else if (expr->op == '-'){
    int a = operate(expr->a);
    int b = operate(expr->b);
    return a - b;
  }else if (expr->op == '*'){
    int a = operate(expr->a);
    int b = operate(expr->b);
    return a * b;
  }else if (expr->op == '/'){
    int a = operate(expr->a);
    int b = operate(expr->b);
    return a / b;
  }else{
    int output = expr->con;
    return output;
  }
}

int main(){
  size_t buffSize = 32768;
  char* buffer = (char*)malloc(sizeof(char)*buffSize);
  fgets(buffer,buffSize,stdin);
  lex testLex = lexer(buffer, strlen(buffer));
  S*  tree    = parse(&testLex  , 0);
  printf("PREFIX NOTATION:");
  printTree(tree);
  printf("\n%d", operate(tree));
  free(testLex.tokens);
  free(tree);
  return 0;
}

