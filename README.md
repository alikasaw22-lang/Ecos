# ECO MORTO — Demo GBA / Capítulo 01

**Capítulo:** A Família do Silêncio  
**Build alvo:** Game Boy Advance (240×160, 15-bit color)  
**Engine/framework:** Butano (C++ para GBA)  
**Status:** protótipo jogável inicial — exploração da casa Moreira.

## O que já está nesta Demo

- Cenário top-down da casa dos Moreira em 240×160.
- Sprite provisório do protagonista.
- Movimento em quatro direções.
- Colisão básica com paredes e divisórias.
- Seis pontos de investigação com textos narrativos.
- Botão B para andar mais rápido.
- Botão A para investigar.
- START para fechar a observação atual.

## Controles

| Botão | Ação |
|---|---|
| D-pad | Mover |
| A | Investigar objeto / ponto próximo |
| B | Caminhar mais rápido |
| START | Fechar texto da pista |

## Estrutura

```text
eco_morto_gba_demo/
├── graphics/
│   ├── house_map.png
│   ├── protagonist.png
│   └── ASSET_NOTES.md
├── include/
├── src/
│   └── main.cpp
├── docs/
└── README.md
```

## Dependências

1. devkitPro instalado com `devkitARM`.
2. Butano instalado em `$DEVKITPRO/butano`.
3. Make instalado no ambiente devkitPro.

O projeto usa os assets PNG em `graphics/`. O Butano gera os headers `bn_*_items_*.h` durante o build.

## Como compilar

Na raiz do projeto, com Butano disponível:

```bash
make
```

O arquivo `.gba` gerado será colocado na raiz (nome definido pelo Makefile/ambiente).

> Este pacote é a base de produção. A configuração exata de build pode variar conforme a versão instalada do Butano e do template do projeto. Se você já tiver um template Butano no repositório, mantenha o `butano.mak` dele e copie `src/` e `graphics/`.

## Próximas etapas recomendadas

1. Separar a casa em tiles reutilizáveis 8×8 e camadas, em vez de uma única imagem de fundo.
2. Implementar sprites animados e NPCs com rotinas e diálogos ramificados.
3. Implementar inventário, caderno de evidências e flags de investigação.
4. Criar transições para porão/Intervalo, sem revelar a entidade cedo demais.
5. Adicionar áudio ambiente, ruído de TV e eventos sonoros posicionais.

## Direção narrativa

A casa não deve conter interações vazias. Cada objeto investigável precisa revelar algo sobre os Moreira, o histórico da residência ou a presença que está aprendendo a imitar uma família.
