# Gerador de senhas

Requisitos (Linux ou WSL): compilador C, make e OpenSSL
(Ubuntu/Debian: `sudo apt install build-essential libssl-dev`).

    make
    ./senhas gerar          # 1 senha de 24 caracteres
    ./senhas gerar 3 32     # 3 senhas de 32 caracteres
    ./senhas abrir 1        # pede a senha de proteção

As senhas são salvas cifradas (AES-256-GCM, PBKDF2) em `cofre.dat`,
na pasta atual. Não apague linhas: o ID é o número da linha.


## Como usar:
Ao baixar os arquivos, deve ser usado o comando:

```
sudo make 
```
ou

```
make
```
Obs.: O comando deve ser dentro da pasta.

## Status

- Versão Beta

## Contribuidores

- CarvalhoLima
- Claude AI
