# Especificação da interface e menus do NSX

Este documento define o escopo funcional da interface. Os nomes podem ser localizados para português e inglês. A referência é o conjunto de funções normalmente encontrado em emuladores de Switch para PC; não é uma cópia literal da interface ou do código de outro projeto.

**Estado:** especificação planejada. Nenhum item abaixo deve ser considerado implementado até existir código, build e teste correspondentes.

## Janela principal

- Barra de menus completa.
- Barra de ferramentas com Adicionar jogos, Atualizar biblioteca, Iniciar, Pausar e Configurações.
- Biblioteca em grade e lista.
- Capas, ícones, nome, região/idioma quando conhecido, versão instalada e estado de compatibilidade.
- Pesquisa, ordenação e filtros.
- Favoritos e coleções.
- Exibição de caminho, tamanho quando disponível e último acesso.
- Painel de progresso/logs sem bloquear a interface.
- Lembrar tamanho, posição, tema e visualização da janela.

## 1. Arquivo

- Adicionar pasta de jogos à biblioteca.
- Carregar arquivo de jogo (formatos suportados serão habilitados conforme o carregador for implementado).
- Abrir conteúdo recente.
- Atualizar/reexaminar biblioteca.
- Abrir pasta de dados do usuário.
- Abrir pasta de capturas.
- Sair.

## 2. Emulação

- Iniciar, pausar, continuar e parar.
- Reiniciar jogo.
- Reiniciar em modo portátil ou modo TV quando suportado.
- Limite de velocidade e opção de velocidade ilimitada.
- Mostrar FPS, velocidade, uso de CPU e memória (quando medidos).
- Tela cheia.
- Salvar/carregar estado somente quando o recurso estiver implementado e validado.

## 3. Exibir

- Alternar grade/lista.
- Mostrar/ocultar barra de ferramentas, painel lateral, barra de status e logs.
- Tamanho das capas e densidade da biblioteca.
- Tema claro/escuro/sistema.
- Escala da interface.
- Tela cheia e proporção da janela.
- Mostrar informações de desempenho.

## 4. Opções

### Geral
- Idioma.
- Tema e escala da interface.
- Confirmações ao parar/sair.
- Atualização e comportamento da biblioteca.

### Caminhos
- Pasta de jogos.
- Pasta de saves.
- Pasta de capturas.
- Pasta de cache.
- Pasta de shaders.
- Pasta de configuração e logs.
- Opção portátil: dados ao lado do executável.

### Sistema
- Perfil de console: portátil/TV.
- Região e idioma emulado.
- Fuso horário.
- Memória e opções de compatibilidade, quando implementadas.
- Firmware e chaves: selecionar arquivos fornecidos legalmente pelo usuário; nunca baixar ou distribuir esses arquivos pelo NSX.

### Gráficos
- Backend gráfico disponível (Vulkan/OpenGL somente quando suportados).
- Dispositivo/adaptador.
- Resolução interna e escala.
- VSync.
- Antialiasing, filtros e anisotropia quando suportados.
- Cache de shaders.
- Precisão gráfica e opções de compatibilidade.
- Limite de memória/cache para máquinas com pouca RAM.

### Áudio
- Ativar/desativar áudio.
- Dispositivo de saída.
- Volume.
- Latência/buffer.
- Opções de sincronização.

### Entrada e controles
- Controle conectado.
- Perfil Jogador 1–4.
- Joy-Con esquerdo/direito, Pro Controller e teclado.
- Mapeamento de botões, eixos e gatilhos.
- Vibração quando suportada.
- Calibração de analógicos.
- Teste de entrada.

### Rede e multiplayer
- Estado e configuração de rede local, apenas quando implementados.
- Não prometer serviços online oficiais da Nintendo.

### Desempenho
- Interpretador/JIT conforme disponibilidade.
- Afinidade e número de threads, se seguro.
- Prioridade do processo.
- Limites de cache e uso de memória.
- Compilação assíncrona de shaders quando suportada.
- Perfil econômico para PCs com 4 GB de RAM.

### Interface
- Colunas da biblioteca.
- Capas e metadados.
- Notificações.
- Confirmações e atalhos de teclado.

## 5. Ferramentas

- Gerenciador de saves: abrir pasta, exportar/importar arquivos do usuário e backup.
- Gerenciador de capturas.
- Gerenciador de cache de shaders: visualizar e limpar.
- Gerenciador de conteúdo adicional e atualizações instaladas, sem fornecer conteúdo protegido.
- Visualizador de logs.
- Relatório de diagnóstico.
- Teste de controles.
- Ferramentas de depuração, ocultas por padrão em builds comuns.

## 6. Ajuda

- Sobre o NSX (versão, commit e licença).
- Documentação.
- Atalhos de teclado.
- Guia de configuração.
- Guia de compatibilidade.
- Abrir pasta de logs.
- Relatar problema com diagnóstico opcional.

## Menu de contexto de cada jogo

- Iniciar.
- Abrir localização do arquivo.
- Propriedades.
- Adicionar/remover dos favoritos.
- Definir/alterar capa.
- Gerenciar atualizações e conteúdo adicional instalado.
- Abrir pasta de saves.
- Criar backup de saves.
- Remover da biblioteca (sem apagar arquivos do usuário).
- Ver relatório de compatibilidade.

## Janela de propriedades do jogo

- Geral: título, caminho, identificador e versão detectados.
- Gráficos: substituições específicas do jogo.
- Controles: perfil específico.
- Compatibilidade: estado, problemas conhecidos e observações.
- Conteúdo: atualizações/DLC reconhecidos pelo carregador.
- Saves: localização e ferramentas de backup.

## Regras de implementação

1. Menus só serão habilitados quando a ação correspondente existir; itens futuros devem aparecer desabilitados ou marcados como planejados.
2. A interface não pode travar durante varredura, compilação de shaders ou carregamento.
3. Preferir carregamento sob demanda de capas e metadados para reduzir RAM.
4. Não apagar arquivos do usuário ao remover um jogo da biblioteca.
5. Não declarar FPS, uso de memória ou compatibilidade sem medição real.
6. Cada recurso precisa de testes automatizados ou procedimento de validação documentado.
7. A interface deve funcionar sem AVX2 e sem exigir GPU dedicada.
