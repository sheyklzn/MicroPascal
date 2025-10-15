
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEXEMA 50
#define MAX_SIMBOLOS 1000

typedef struct {
    char tipo[30];
    char lexema[MAX_LEXEMA];
    int linha;
    int coluna;
} Token;

typedef struct {
    char lexema[MAX_LEXEMA];
    char tipo[30];
} Simbolo;

Simbolo tabela[MAX_SIMBOLOS];
int tabelaCount = 0;

int buscarTS(char *lexema) {
    for (int i = 0; i < tabelaCount; i++)
        if (strcmp(tabela[i].lexema, lexema) == 0)
            return i;
    return -1;
}

void adicionarTS(char *lexema, char *tipo) {
    if (buscarTS(lexema) == -1 && (strcmp(tipo,"PalavraReservada")==0 || strcmp(tipo,"Identificador")==0)) {
        strcpy(tabela[tabelaCount].lexema, lexema);
        strcpy(tabela[tabelaCount].tipo, tipo);
        tabelaCount++;
    }
}

int ehPalavraReservada(char *lexema) {
    char *reservadas[] = {"program","begin","end","var","integer","real","if","then","else","while","do","read","write"};
    int n = sizeof(reservadas)/sizeof(reservadas[0]);
    for (int i=0;i<n;i++)
        if (strcmp(lexema,reservadas[i])==0)
            return 1;
    return 0;
}

Token proximoToken(FILE *fp, int *linha, int *coluna) {
    Token token;
    char c;
    int pos=0;
    token.linha=*linha;
    token.coluna=*coluna;

    do {
        c=fgetc(fp);
        (*coluna)++;
        if(c=='\n'){(*linha)++;*coluna=0;}
    } while(isspace(c));

    if(c==EOF){strcpy(token.tipo,"EOF"); strcpy(token.lexema,"EOF"); return token;}

    if(c=='{'){
        int aberto=1;
        while(aberto && (c=fgetc(fp))!=EOF){
            if(c=='\n'){(*linha)++;*coluna=0;}
            if(c=='}') aberto=0;
        }
        if(aberto){strcpy(token.tipo,"Erro"); strcpy(token.lexema,"ComentarioNaoFechado"); return token;}
        else return proximoToken(fp,linha,coluna);
    }

    if(isalpha(c)){
        token.lexema[pos++]=c;
        while(isalnum(c=fgetc(fp))){token.lexema[pos++]=c; (*coluna)++;}
        token.lexema[pos]='\0';
        ungetc(c,fp);
        if(ehPalavraReservada(token.lexema)) strcpy(token.tipo,"PalavraReservada");
        else strcpy(token.tipo,"Identificador");
        adicionarTS(token.lexema,token.tipo);
        return token;
    }

    if(isdigit(c)){
        token.lexema[pos++]=c;
        int ponto=0;
        while(isdigit(c=fgetc(fp)) || c=='.'){
            if(c=='.'){ if(ponto) break; ponto=1;}
            token.lexema[pos++]=c; (*coluna)++;
        }
        token.lexema[pos]='\0';
        ungetc(c,fp);
        strcpy(token.tipo,"Numero");
        return token;
    }

    if(c=='"'){
        token.lexema[pos++]=c;
        int fechado=0;
        while((c=fgetc(fp))!=EOF){
            token.lexema[pos++]=c;
            (*coluna)++;
            if(c=='"'){fechado=1; break;}
            if(c=='\n'){(*linha)++;*coluna=0; break;}
        }
        token.lexema[pos]='\0';
        if(!fechado){strcpy(token.tipo,"Erro"); strcpy(token.lexema,"StringNaoFechada");}
        else strcpy(token.tipo,"String");
        return token;
    }

    switch(c){
        case '+': case '-': case '*': case '/': case '=': case '<': case '>': case '(': case ')': case ';': case ',': case '.':
            token.lexema[0]=c; token.lexema[1]='\0'; strcpy(token.tipo,"Operador"); return token;
        case ':':
            c=fgetc(fp);
            if(c=='='){token.lexema[0]=':'; token.lexema[1]='='; token.lexema[2]='\0'; strcpy(token.tipo,"Operador");}
            else{ungetc(c,fp); token.lexema[0]=':'; token.lexema[1]='\0'; strcpy(token.tipo,"Operador");}
            return token;
        default:
            token.lexema[0]=c; token.lexema[1]='\0'; strcpy(token.tipo,"Erro"); return token;
    }
}

int main(){
    FILE *fp=fopen("teste.pas","r");
    if(!fp){printf("Erro ao abrir arquivo.\n"); return 1;}
    FILE *out=fopen("saida.lex","w");
    if(!out){printf("Erro ao criar arquivo de saída.\n"); return 1;}

    int linha=1, coluna=0;
    Token t;
    do{
        t=proximoToken(fp,&linha,&coluna);
        fprintf(out,"<%s, %s, %d, %d>\n",t.tipo,t.lexema,t.linha,t.coluna);
    }while(strcmp(t.tipo,"EOF")!=0);

    printf("Tabela de Simbolos:\n");
    for(int i=0;i<tabelaCount;i++)
        printf("%s\t%s\n",tabela[i].tipo,tabela[i].lexema);

    fclose(fp); fclose(out);
    printf("Análise Léxica concluída. Tokens salvos em 'saida.lex'\n");
    return 0;
}
