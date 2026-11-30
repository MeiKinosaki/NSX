# NSX frontend — estado da implementação

## Entregue nesta etapa

- Janela principal Win32.
- Barra de menus: Arquivo, Emulação, Exibir, Opções, Ferramentas e Ajuda.
- Biblioteca em tabela com Nome, Tipo e Localização.
- Seletor nativo de pastas.
- Inclusão de pastas na lista da sessão.
- Barra de ferramentas com Adicionar pasta e Atualizar.
- Alternância de visibilidade da barra de ferramentas e da barra de status.
- Mensagens explícitas para ações ainda não implementadas.
- Workflow de compilação Windows x64 com CMake/MSVC.

## Limitações atuais

- Adicionar pasta apenas registra o caminho na lista da sessão; não varre arquivos nem detecta jogos.
- Atualizar limpa a lista da sessão; não executa uma varredura.
- Iniciar/Pausar/Parar não executam emulação.
- Opções, logs e saves ainda são marcadores de interface.
- Não há CPU ARM64, GPU, kernel, áudio, carregador NSP/XCI, controles ou saves implementados.
- Ainda não há build validado; o workflow precisa executar no GitHub Actions.

## Critério para considerar esta etapa validada

1. Workflow Windows x64 concluído com sucesso.
2. Executável abre sem erro.
3. Cada menu é verificado manualmente.
4. Seletor de pasta e redimensionamento da janela testados.
5. Nenhum recurso de emulação é anunciado como funcional sem implementação e teste.
