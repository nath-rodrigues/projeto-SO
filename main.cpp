#include "janelaprincipal.h"

#include <QApplication>

// Ponto de entrada da aplicação: inicializa o Qt, cria a janela principal e
// entra no laço de eventos da interface gráfica
int main(int argc, char *argv[])
{
    QApplication aplicativo(argc, argv);
    JanelaPrincipal janela;
    janela.show();
    return aplicativo.exec();
}
