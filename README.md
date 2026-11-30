# NSX — Nintendo Switch Emulator

Emulador independente de Nintendo Switch 1 para Windows 10/11 x64, com foco em eficiência de memória e compatibilidade com computadores modestos.

> **Estado atual:** fase de estruturação e especificação. A interface, os subsistemas de emulação, a compilação e a compatibilidade ainda não estão implementados ou validados.

## Objetivos

- Windows 10/11 de 64 bits.
- Meta de funcionamento em computadores com até 4 GB de RAM; isso é uma meta de otimização, não uma garantia de que todos os jogos funcionarão.
- AVX2 não obrigatório.
- Distribuição portátil, sem instalador.
- CPU ARMv8-A/AArch64, GPU NVIDIA Tegra X1 (Maxwell), memória, kernel/serviços, áudio, entrada e carregamento de conteúdo.
- Compilação e testes automatizados via GitHub Actions sempre que possível.

## Interface e menus

O NSX terá uma interface completa, com organização de menus inspirada nas funções comuns dos emuladores de Nintendo Switch para PC (sem copiar código, marcas visuais ou recursos proprietários). A lista funcional está em [docs/MENUS.md](docs/MENUS.md).

Menus planejados:
- Arquivo
- Emulação
- Exibir
- Opções
- Ferramentas
- Ajuda

A biblioteca também terá ações por jogo, propriedades, capas, filtros, favoritos, caminhos de conteúdo e indicadores de compatibilidade.

## Estrutura de desenvolvimento

A arquitetura será modular: núcleo, CPU ARM64, memória/MMU, kernel e serviços, GPU/renderer, áudio, sistema de arquivos, carregador, entrada, interface e testes.

## Progresso

| Área | Estado |
|---|---|
| Repositório e identidade | Criados |
| Especificação da interface | Em documentação |
| Código do emulador | Ainda não implementado |
| Compilação Windows | Não validada |
| Testes | Não executados |
| Build portátil | Não disponível |

## Aviso

O usuário deve utilizar somente jogos, firmware e chaves obtidos legalmente de seu próprio console. O NSX não incluirá jogos, firmware ou chaves protegidos por direitos autorais.

## Licença

Consulte [LICENSE](LICENSE).