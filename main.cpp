#include <iostream>
#include <QDebug>
#include <QWidget>
#include <openslide.h>

int main(int argc, char** argv){
    std::cout << "Hello World." << std::endl;
    qDebug() << "Qt says hello as well";
    openslide_t *img;
    QWidget *widget;
    
    return EXIT_SUCCESS;
}