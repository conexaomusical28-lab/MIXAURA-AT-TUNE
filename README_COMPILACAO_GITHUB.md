# Mix Aura Auto-Tune 007 — pacote para compilacao Windows

Este ZIP contem o projeto completo de codigo-fonte e o workflow do GitHub Actions.

## Como compilar no GitHub
1. Extraia o ZIP e envie **todo o conteudo** para a raiz de um repositorio GitHub (incluindo a pasta oculta `.github` e a pasta `auto-tune-007-plugin`).
2. Use a branch `main`. O workflow inicia automaticamente quando os arquivos do plugin forem enviados; tambem pode ser iniciado em Actions > Mix Aura Auto Tune — Windows VST3 validation > Run workflow.
3. O runner Windows 2022 configura JUCE com Visual Studio 2022, compila VST3 e Standalone, executa CTest e valida o VST3 com pluginval.
4. O pacote Windows aparece em Actions > workflow concluido > Artifacts, com o nome `MIX-AURA-AUTO-TUNE-007-Win64`.

## Importante
- O arquivo ZIP atual e o **codigo-fonte**, nao o plugin VST3 pronto.
- O enquadramento inicial do editor foi reduzido para 880 x 639 px e mantem proporcao fixa.
- O grafico tem viewport vertical fixo; as linhas continuam acompanhando a afinacao para mostrar a correcao em tempo real.
- Leia `auto-tune-007-plugin/STATUS_VALIDACAO_2026-12-08.txt` para ver o que foi testado e o que ainda depende do runner Windows e do FL Studio.
