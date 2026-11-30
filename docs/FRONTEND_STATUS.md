# NSX frontend — estado da implementação

## Entregue nesta etapa

- Janela principal Win32.
- Barra de menus: Arquivo, Emulação, Exibir, Opções, Ferramentas e Ajuda.
- Biblioteca em tabela com Nome, Tipo e Localização.
- Seletor nativo de pastas.
- Inclusão de pastas na lista da sessão.
- Varredura recursiva por arquivos com extensões NSP, XCI, NCA, NRO, NSZ e XCZ.
- Atualização da lista revarre as pastas adicionadas durante a sessão.
- Barra de ferramentas com Adicionar pasta e Atualizar.
- Alternância de visibilidade da barra de ferramentas e da barra de status.
- Mensagens explícitas para ações ainda não implementadas.
- Workflow de compilação Windows x64 com CMake/MSVC.

## Limitações atuais

- A biblioteca reconhece arquivos somente pela extensão; não valida conteúdo, chaves, integridade ou compatibilidade.
- As pastas adicionadas ainda não são persistidas depois de fechar o NSX.
- A varredura recursiva pode levar tempo em diretórios muito grandes; ainda não é executada em thread separada.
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
