# NSX frontend — estado da implementação

## Entregue nesta etapa

- Janela principal Win32 e menus principais.
- Biblioteca em tabela com nome, tipo e localização.
- Seletor nativo de pastas e varredura recursiva de arquivos NSP, XCI, NCA, NRO, NSZ e XCZ.
- Persistência dos caminhos da biblioteca em `%APPDATA%\\NSX\\library_folders.txt`.
- Restauração automática das pastas existentes ao iniciar o programa.
- Atualização da biblioteca sem apagar os caminhos salvos.

## Limitações atuais

- A detecção é somente por extensão; não valida conteúdo, chaves, integridade ou compatibilidade.
- A varredura é síncrona e pode bloquear a janela em pastas grandes.
- A biblioteca ainda não tem capas, favoritos, metadados ou banco de dados de títulos.
- Iniciar/Pausar/Parar não executam emulação.
- Opções, logs e saves ainda são marcadores de interface.
- Não há CPU ARM64, GPU, kernel, áudio, carregador NSP/XCI, controles ou saves implementados.
- A revisão atual ainda precisa de build e teste confirmados pelo GitHub Actions.

## Critérios de validação

1. GitHub Actions Windows x64 concluído com sucesso.
2. Abrir e fechar o programa.
3. Adicionar uma pasta e confirmar que reaparece após reiniciar.
4. Atualizar a biblioteca e conferir que os arquivos reconhecidos não duplicam.
5. Confirmar que caminhos inexistentes são ignorados na inicialização.