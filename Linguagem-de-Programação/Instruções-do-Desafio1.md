## PROGRAMA DESAFIO 1

1 – Pesquise as funções de biblioteca abaixo que manipulam arquivos.
 	fopen();
  fclose();
	fwrite();    
	fread();    
  exit(0);

2 - Escreva um programa que tem 1 vetor bidimensional livro[3][20] e 1 vetor bidimensional autor[3]20] declarados como variáveis globais. 

Na função main() faça um menu com as seguintes funções: 
   1 – entrada de todos os dados.
   2 – lista todos os dados na tela.
   3 – pesquisa um livro completo e mostra todos os dados na tela
   4 – pesquisa o autor pelo 1. letra e mostra todos os dados na tela.
   5 – altera todos os dados. Pesquisa pelo livro completo.
   6 – exclui dados. Pesquisa pelo livro completo.   
   7 - saída

OBS: Os 2 vetores devem ser escritos e lidos de um arquivo.

- Cada uma das opções do menu é uma função no programa. 
- Não pode usar nenhuma função de biblioteca a não ser as 6 da apostila e as funções de manipulação fread(), fwrite()  fopen() e fclose()..
- Os vetores dos livros são as chaves primárias do banco de dados. Portanto não pode ter 2 livros iguais.
- Os autores estão ligados ao livro sequencialmente.
- Usuário inteligente, não necessita de condições de testes.
