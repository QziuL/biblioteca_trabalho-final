# Sistema de Biblioteca em C

Trabalho final da disciplina optativa de **Programação para IoT**, desenvolvido em **linguagem C** no **IFPR – Campus Paranaguá**.

O projeto é um sistema de gerenciamento de biblioteca executado no terminal. Os dados ficam salvos em um arquivo binário (`biblioteca.dat`), então as informações continuam disponíveis entre uma execução e outra.

---

## Funcionalidades

- Cadastro de livros
- Listagem dos livros cadastrados
- Busca de livros
- Edição e remoção de registros
- Persistência dos dados em arquivo binário (`biblioteca.dat`)

---

## Estrutura do projeto

| Arquivo             | Descrição                                                  |
|---------------------|------------------------------------------------------------|
| `trabalhofinal.c`   | Código-fonte do sistema                                    |
| `trabalhofinal.exe` | Executável já compilado para Windows                       |
| `biblioteca.dat`    | Arquivo binário onde os registros da biblioteca são salvos |

---

## Tecnologias

- Linguagem **C**
- Bibliotecas padrão (`stdio.h`, `stdlib.h`, `string.h`) <!-- TODO: confirmar -->
- Manipulação de arquivos binários (`fopen`, `fread`, `fwrite`)

---
