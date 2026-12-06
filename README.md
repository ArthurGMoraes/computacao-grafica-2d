# CG TP1: Algoritmos da Unidade 1

Uso de IA: todos os requisitos da entrega foram feitos à mão, como os algoritmos de fill, rasterização e recorte. A hierarquia da estrura de dados e o loop base também. TODA a UI da versão final foi feita usando IA (tinha esquecido que SFML era tão chato). Algumas funções como zoom e desfazer foram implementadas usando IA também. Também usei IA para resolver um problema que estava acontecendo com os fills que desapareciam quando desenhava/recortava - foi resolvido criando uma camada própria para os fills que são linkados ao polígonos e podem sofrer todas as transformções. Algumas outras partes acabaram sendo alteradas nesses processos (como a criação de "notices" nas estruturas para alimentar a UI).

O resto desse arquivo também foi feito usando IA:

## Conteúdo da entrega

| Arquivo | O que é |
| --- | --- |
| `README.md` | Este arquivo. |
| `CG_TP1_ARTHUR_GONCALVES_DE_MORAES_INSTALADOR.exe` | Instalador para Windows. Instala o programa, as bibliotecas (SFML e MinGW), o código-fonte e os atalhos no Menu Iniciar e na Área de Trabalho. |
| `CG_TP1_ARTHUR_GONCALVES_DE_MORAES_EXECUTAVEL.zip` | Versão portátil: o `CG_TP1.exe` com todas as DLLs, sem precisar instalar. |
| `src` | Código completo (exceto cmake) |

## Como executar

**Pelo instalador:**
1. Abra o `CG_TP1_ARTHUR_GONCALVES_DE_MORAES_INSTALADOR.exe` e siga os passos. Ele instala tudo; não é preciso escolher nada.
2. Abra o programa pelo atalho **CG_TP1** na Área de Trabalho ou no Menu Iniciar.

O instalador não pede permissão de administrador. O programa fica em `%LOCALAPPDATA%\Programs\CG_TP1`. Para remover, use “Aplicativos instalados” do Windows ou o atalho “Desinstalar CG_TP1”.

**Pela versão portátil:** extraia todo o `CG_TP1_ARTHUR_GONCALVES_DE_MORAES_EXECUTAVEL.zip` e abra o `CG_TP1.exe`. Deixe as DLLs na mesma pasta do `.exe`.

Nos dois casos não é preciso instalar SFML, compilador nem nada mais, e não é preciso internet.

## O que foi implementado

A janela tem uma **Área de Desenho** que funciona como uma matriz de pixels. Todos os pixels são calculados pelos algoritmos do próprio trabalho. A biblioteca SFML serve só para abrir a janela, ler o mouse e mostrar os pixels.

| Tema | Algoritmos |
| --- | --- |
| Transformações 2D | Translação, rotação, escala e reflexões X, Y e XY, com matrizes 3×3 em coordenadas homogêneas. Os fatores são informados pelo usuário. |
| Rasterização de retas | DDA e Bresenham |
| Rasterização de circunferência | Bresenham |
| Recorte | Cohen-Sutherland (regiões codificadas) e Liang-Barsky (equação paramétrica) |
| Preenchimento | Boundary Fill e Flood Fill, com vizinhança 4 e 8 |
| Estrutura de dados | Ponto, reta, polígono e círculo, selecionáveis por região retangular |

## Como usar

Os botões ficam na barra lateral, à esquerda, separados por seção.

- **Desenho**
  - **Ponto:** um clique.
  - **Linha:** dois cliques.
  - **Círculo:** dois cliques, o centro e um ponto do contorno.
  - **Polígono:** um clique em cada vértice. Para fechar, use o **clique direito** na tela ou o botão **Terminar Polígono** (mínimo de 3 vértices).
  - **Cancelar:** descarta a forma que ainda não foi terminada.
- **Rasterização e Zoom**
  - **DDA** e **Bresenham** escolhem o algoritmo de reta.
  - **Zoom −** e **Zoom +** ampliam os pixels (1x, 2x, 4x e 8x).
  - Com zoom, use as **barras de rolagem** ou a roda do mouse (com Shift, para os lados) para ver o resto da Área de Desenho.
- **Edição**
  - **Desfazer:** volta a última ação.
  - **Excluir Selecionados:** apaga os objetos selecionados.
  - **Limpar Tela:** apaga tudo.
- **Seleção e Transformações**
  - **Selecionar:** arraste um retângulo; são selecionados os objetos que ficarem totalmente dentro dele.
  - **Selecionar Tudo:** seleciona todos os objetos.
  - Para transformar: digite os valores (Tx/Ty, ângulo em graus, Sx/Sy) e clique em **Aplicar**.
  - **Refletir X/Y/XY:** aplica direto, sem valor.
- **Recorte**
  - **Janela de Recorte:** arraste um retângulo; o recorte vale na hora para todos os objetos.
  - Escolha **Cohen-Sutherland** ou **Liang-Barsky**.
  - **Limpar Recorte:** mostra tudo de novo.
- **Preenchimento:** escolha **Boundary fill** ou **Flood fill** e a cor, e clique dentro da região.

**Convenções:**
- A origem fica no canto superior esquerdo e o Y cresce para baixo. Por isso, um ângulo positivo gira no sentido horário na tela.
- Rotação, escala e reflexões são feitas em torno do centro de cada objeto.
- A reflexão XY inverte X e Y ao mesmo tempo.
- Um círculo com escala não uniforme continua círculo: o raio é multiplicado por √|Sx·Sy|.
- O recorte não altera os objetos guardados, só o desenho.
- A pintura feita dentro de um polígono ou círculo acompanha a forma nas transformações.



**Organização do código (`src/`):**

| Pasta | Conteúdo |
| --- | --- |
| `algorithms/` | DDA, Bresenham (reta) e Bresenham (circunferência) |
| `clipping/` | Cohen-Sutherland e Liang-Barsky |
| `transform/` | Matrizes 3×3 e transformações |
| `fill/` | Matriz de pixels, Boundary Fill, Flood Fill e as camadas de pintura |
| `geometry/` | Ponto, reta, polígono, círculo e a cena |
| `rendering/` | Área de Desenho e conversão de coordenadas |
| `interaction/` | Ferramentas, seleção e mouse |
| `ui/` | Botões, campos, barras de rolagem e painéis |
| `app/` | Laço principal da aplicação |

