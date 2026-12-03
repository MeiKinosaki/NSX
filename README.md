# NSX 0.11.0 — Nintendo Switch 1 Emulator

Emulador independente de Nintendo Switch 1 para Windows 10/11 x64, com foco em eficiência de memória e compatibilidade experimental com computadores modestos.

> **Estado real do protótipo:** protótipo de interface Win32 e núcleo AArch64 experimental. Há módulos iniciais de memória linear, busca/execução de algumas instruções, operações LDR/STR e desvios. Isso não constitui uma CPU completa, MMU, kernel Horizon ou emulador capaz de executar jogos.

## Objetivos

- Windows 10/11 de 64 bits.
- Meta de otimização para computadores com até 4 GB de RAM; não é garantia de desempenho ou compatibilidade.
- Frente transversal de estabilidade de memória: orçamento de alocações do NSX, medição de pico, níveis de pressão e RAM convidada paginada sob demanda para reduzir reservas físicas desnecessárias.
- AVX2 não obrigatório.
- Distribuição portátil, sem instalador.
- CPU ARMv8-A/AArch64, GPU NVIDIA Tegra X1 (Maxwell), memória/MMU, kernel/serviços, áudio, entrada e carregamento de conteúdo.
- Compilação e testes automatizados via GitHub Actions.

## Estado implementado no código

| Componente | Estado verificado no código |
|---|---|
| Janela principal Win32 | Implementada no protótipo |
| Menus Arquivo/Emulação/Exibir/Opções/Ferramentas/Ajuda | Criados; várias ações ainda são avisos de recurso planejado |
| Adicionar pastas e persistir lista | Implementado |
| Varredura recursiva de extensões NSP, XCI, NCA, NRO, NSZ e XCZ | Implementada; apenas reconhecimento de extensão |
| Pesquisa por nome/caminho | Implementada |
| Filtro por formato | Implementado |
| Favoritos persistentes | Implementados |
| Ordenação por colunas | Implementada |
| Propriedades básicas do arquivo | Implementadas |
| Iniciar/pausar/parar emulação | Não implementado |
| Leitura/validação dos formatos de jogo | Não implementada |
| CPU ARM64 completa | Não implementada; interpretador experimental com subconjunto limitado de instruções |
| RAM linear experimental | Implementada; sem mapa físico do Switch |
| RAM paginada sob demanda | Backend da máquina ARM64; páginas de 4 KiB são alocadas na primeira escrita, leituras de páginas ausentes retornam zero e páginas residentes são contabilizadas no MemoryBudget |
| Escritas escalares entre páginas | 16/32/64 bits preparam todas as páginas necessárias e reservam o orçamento em conjunto antes de modificar bytes; falha de reserva/alocação não deixa escrita parcial |
| MemoryBudget | Contabilidade experimental de reservas do NSX, limite configurável, pico de uso e níveis Normal/Moderate/High/Critical; ainda não intercepta todas as alocações nem mede a RAM total do sistema |
| Mapeador de páginas | Tradução software de páginas de 4 KiB com permissões R/W/X |
| Walker AArch64 experimental | Caminhada de tabelas de quatro níveis, descritores de tabela/página e bloco, TTBR0 configurável, verificações básicas de permissão e cache TLB por software com invalidação em alterações de descritores |
| Busca/execução de instruções via máquina experimental | Implementada parcialmente; fetch e acessos de dados usam RAM paginada sob demanda; tradução MMU continua opcional |
| LDR/STR escalares com imediato | Implementados parcialmente; cobertura limitada |
| Desvios B/BL/BR/RET/B.cond/CBZ/CBNZ | Código implementado; validação automatizada pendente |
| MOVN/MOVZ/MOVK (imediatos wide, 32/64 bits) | Implementados no interpretador; testes CPU aprovados na CI Windows x64 na revisão `2a87c90` |
| MRS/MSR (CurrentEL, VBAR_EL1, ELR_EL1, SPSR_EL1, ESR_EL1, FAR_EL1, TPIDR_EL0) | Subconjunto experimental com checagem básica de EL1 |
| Entrada de exceção síncrona EL1 | Modelo simplificado; não representa toda a arquitetura ARM |
| MMU ARMv8 completa e TLB hardware | Não implementados; há walker experimental de quatro níveis e mapeador software |
| Registradores de sistema completos e interrupções | Não implementados; subset MRS/MSR experimental e ERET inicial implementados |
| GPU/renderer, áudio e controles emulados | Não implementados |
| Save states, capas e download de metadados | Não implementados |
| Núcleo ARM64 inicial | Implementação experimental parcial; não compatível ainda com software real do Switch |
| Testes automatizados do núcleo | 6 executáveis CTest aprovados na revisão `2a87c90`; cobertura ainda parcial, sem validar compatibilidade com software real do Switch |
| Execução de jogos | Não implementada nem comprovada |

## Arquitetura planejada

A implementação será modular: núcleo, CPU ARM64, memória/MMU, kernel e serviços, GPU/renderer, áudio, sistema de arquivos, carregador, entrada, interface e testes. O núcleo experimental inclui uma região RAM linear, fetch de instruções e um subconjunto de instruções AArch64. A entrada de exceção EL1 é simplificada. Não há ainda SIMD/FP, interrupções completas ou integração com o sistema do Switch. O mapeamento de páginas e o walker MMU experimental estão descritos nas seções acima.

## Estabilidade e uso de memória

A frente de redução de travamentos por falta de memória faz parte de todas as etapas do desenvolvimento. O primeiro módulo `MemoryBudget` acompanha reservas explicitamente registradas pelo núcleo, impede novas reservas acima do orçamento configurado e informa pressão de memória e pico observado. Ainda não é um alocador global, não mede sozinho o consumo total do Windows e não garante ausência de travamentos. A versão 0.9.0 adicionou `PagedArm64Memory`, uma região esparsa com páginas de 4 KiB sob demanda. Na versão 0.10.0, a máquina ARM64 passou a usar esse backend no fetch de instruções e nos acessos escalares LDR/STR. Na versão 0.11.0, escritas escalares de 16/32/64 bits que cruzam páginas preparam todas as páginas necessárias e reservam o orçamento em conjunto antes de modificar bytes. Se a reserva ou alocação falhar, a operação retorna falha sem escrita parcial. Leituras de páginas ausentes continuam retornando zero. A implementação continua experimental e não é paginação para disco; o MMU ainda é opcional. Próximas etapas: integrar limites e pressão aos caches e buffers de GPU, shaders, texturas, serviços e carregamento de conteúdo.

## Build e validação

O CMake configura o executável Win32 e bibliotecas/testes iniciais do núcleo. A existência dessa configuração não comprova uma compilação bem-sucedida. A CI Windows x64 configurou e compilou o projeto e executou os seis testes CTest com sucesso na revisão `2a87c90` (3 de dezembro de 2026). O workflow de build também publicou o artefato portátil `NSX-windows-x64`. A execução manual no Windows e testes em hardware com 4 GB de RAM ainda precisam ser validados.

## Formatos

As extensões atualmente identificadas pela biblioteca são NSP, XCI, NCA, NRO, NSZ e XCZ. O NSX ainda não interpreta esses formatos, não valida chaves/firmware e não inicializa jogos.

## Interface e menus

O escopo completo da interface está documentado em [docs/MENUS.md](docs/MENUS.md). Os itens existentes no menu que ainda não têm implementação devem ser tratados como planejados, não como recursos funcionais.

## Uso legal

O usuário deve utilizar somente jogos, firmware e chaves obtidos legalmente de seu próprio console. O NSX não inclui nem distribui jogos, firmware ou chaves protegidos por direitos autorais.

## Licença

Consulte [LICENSE](LICENSE).

## Histórico de versões

- **0.11.0** — escritas escalares de 16/32/64 bits que cruzam páginas preparam as páginas e reservam o orçamento antes de modificar a memória; testes cobrem sucesso, recusa por orçamento insuficiente, leitura cruzada e liberação. A CI Windows x64 compilou o projeto e aprovou os seis executáveis de teste na revisão `e0402df`. Testes em hardware real e execução de jogos continuam pendentes.

- **0.10.0** — conecta `PagedArm64Memory` à máquina ARM64. Fetch de instruções e acessos LDR/STR passam a usar RAM esparsa; o orçamento pode ser compartilhado com a máquina. Inclui teste de execução usando uma página residente. Build e execução dos testes ainda não comprovadas.

- **0.9.0** — adiciona `PagedArm64Memory`, RAM esparsa com páginas de 4 KiB alocadas na primeira escrita, leituras zero em páginas ausentes, contabilização por página no `MemoryBudget`, limpeza e testes de limite de orçamento. Ainda não integrada ao caminho de execução da máquina.

- **0.8.2** — integra a RAM linear experimental ao `MemoryBudget`: reserva orçamento antes de alocar, libera a reserva no destrutor e adiciona teste de rejeição por orçamento insuficiente e liberação ao destruir. Isso cobre apenas essa RAM, não todas as alocações do processo.

- **0.6.0** — adiciona walker experimental AArch64 de quatro níveis, com suporte inicial a descritores de tabelas, páginas de 4 KiB e blocos, TTBR0 configurável e testes básicos de permissões. Ainda não é uma MMU ARMv8 completa; build/testes pendentes.
- **0.5.0** — adiciona mapeador MMU experimental por páginas de 4 KiB, permissões R/W/X e operações map/unmap.
- **0.4.0** — adiciona subset experimental de `MRS/MSR`, acesso a `CurrentEL`, `VBAR_EL1`, `ELR_EL1`, `SPSR_EL1`, `ESR_EL1`, `FAR_EL1` e `TPIDR_EL0`, com checagem básica de privilégio. Build e testes ainda não validados.
- **0.3.0** — adiciona retorno de exceção `ERET` e corrige o teste de `RET` para refletir o retorno normal de fluxo.
- **0.2.0** — núcleo ARM64 experimental: memória linear, ciclo inicial de fetch/execute, subset de LDR/STR e desvios, estado/entrada simplificada de exceção EL1.
- **0.1.0** — protótipo inicial da interface e biblioteca.
