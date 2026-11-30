# NSX frontend — estado da implementação

## Implementado em código

- Janela principal Win32 com menus Arquivo, Emulação, Exibir, Opções, Ferramentas e Ajuda.
- Biblioteca em tabela com nome, tipo e localização.
- Seletor nativo de pastas e varredura recursiva por extensões NSP, XCI, NCA, NRO, NSZ e XCZ.
- Persistência das pastas em `%APPDATA%\\NSX\\library_folders.txt`.
- Persistência dos favoritos em `%APPDATA%\\NSX\\favorites.txt`.
- Menu de contexto com Iniciar (ainda indisponível), Favoritos, Abrir localização e Propriedades.
- Abertura do Explorer selecionando o arquivo e exibição básica das propriedades.

## Validação

- Uma revisão anterior do frontend compilou com sucesso.
- As revisões que introduziram o menu de contexto/favoritos falharam no MSVC por sequências `\\n` literais gravadas fora de strings e declarações duplicadas.
- O arquivo `src/frontend/win32_main.cpp` foi reescrito para remover esses problemas.
- A nova revisão `367e54f` foi enviada ao GitHub Actions; no momento da atualização, a execução está na fila. Portanto, a compilação dessa revisão ainda não está confirmada.

## Limitações

- Extensão reconhecida não comprova que o conteúdo seja válido, íntegro ou compatível.
- Varredura síncrona pode bloquear a janela em pastas grandes.
- Não há capas, metadados reais, grade, filtro de favoritos ou busca.
- Iniciar/Pausar/Parar ainda não executam emulação.
- CPU ARM64, GPU Tegra X1, kernel Horizon, áudio, controles e carregador de jogos não estão implementados.

## Critérios de validação manual

1. Executar o NSX no Windows.
2. Adicionar uma pasta e reiniciar o programa para verificar persistência.
3. Confirmar a varredura sem duplicações.
4. Adicionar/remover favorito e reiniciar para verificar persistência.
5. Testar abrir localização e propriedades de um arquivo selecionado.
6. Confirmar que os recursos ainda não implementados não aparentam iniciar jogos.
