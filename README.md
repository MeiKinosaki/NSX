# NSX — Nintendo Switch 1 Emulator

Emulador independente de Nintendo Switch 1 para Windows 10/11 x64, com foco em eficiência de memória e compatibilidade experimental com computadores modestos.

> **Estado real:** protótipo inicial de interface Win32. A biblioteca reconhece extensões de arquivos e oferece algumas operações de organização; não existe ainda um núcleo de emulação, carregador de jogos ou execução de conteúdo.

## Objetivos

- Windows 10/11 de 64 bits.
- Meta de otimização para computadores com até 4 GB de RAM; não é garantia de desempenho ou compatibilidade.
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
| CPU ARM64 completa, memória/MMU e kernel Horizon | Não implementados; existe apenas um interpretador inicial limitado |
| GPU/renderer, áudio e controles emulados | Não implementados |
| Save states, capas e download de metadados | Não implementados |
| Núcleo ARM64 inicial | Implementado parcialmente: NOP, MOVZ, ADD/SUB imediato, B e RET; subset experimental |\n| Testes unitários ARM64 | Criados; aguardando execução automatizada |\n| Execução de jogos | Não implementada nem comprovada |

## Arquitetura planejada

A implementação será modular: núcleo, CPU ARM64, memória/MMU, kernel e serviços, GPU/renderer, áudio, sistema de arquivos, carregador, entrada, interface e testes. O módulo inicial da CPU foi integrado ao CMake, com suporte experimental a um conjunto muito pequeno de instruções AArch64. Ele ainda não é uma CPU completa: não há memória/instruction fetch, exceções, interrupções, SIMD/FP, MMU ou integração com o sistema do Switch.

## Build e validação

O CMake atual cria somente o executável Win32 NSX a partir de src/frontend/win32_main.cpp. A existência dessa configuração não comprova uma compilação bem-sucedida. A build da revisão mais recente, a execução manual no Windows, o pacote portátil e testes em hardware com 4 GB de RAM ainda precisam ser validados.

## Formatos

As extensões atualmente identificadas pela biblioteca são NSP, XCI, NCA, NRO, NSZ e XCZ. O NSX ainda não interpreta esses formatos, não valida chaves/firmware e não inicializa jogos.

## Interface e menus

O escopo completo da interface está documentado em [docs/MENUS.md](docs/MENUS.md). Os itens existentes no menu que ainda não têm implementação devem ser tratados como planejados, não como recursos funcionais.

## Uso legal

O usuário deve utilizar somente jogos, firmware e chaves obtidos legalmente de seu próprio console. O NSX não inclui nem distribui jogos, firmware ou chaves protegidos por direitos autorais.

## Licença

Consulte [LICENSE](LICENSE).