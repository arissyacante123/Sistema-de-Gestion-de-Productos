#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define A 1.8 //Precio chileno a moneda Arg


typedef struct{
    long long idProducto;
    char nombre_producto[60];
    float precio,precio_costo,precio_total,porcentaje;
}Producto;

void menu(int &opcion);
void agregar();
void agregarPro(Producto a,FILE *fp);
void convertidor(Producto &a);
void ordenamiento();
void ordenar(Producto a[],long cant);
void muestra();
void eliminar();
void buscarCodigoEliminar(long long id,int &encontrado);
void actualizar();
void buscarCod(long long id,float precio,float por,int &bandera);

int main(){
    int opcion;
    menu(opcion);

    while(opcion!=5){
        switch (opcion){
            case 1:
            agregar();
            ordenamiento();
            break;
        case 2:
            muestra();
            break;
        case 3:
            eliminar();
            break;
        case 4:
            actualizar();
            break;
        default:
            printf("Numero invalido\n");
            break;
        }
        menu(opcion);
    }

    getchar();
    getchar();
}

void menu(int &opcion){
    printf("1_Agregar Productos\n2_Ver Productos\n3_Eliminar Producto\n4_Actualizar Producto\n5_Salir\nIngrese opcion: ");
    scanf("%i",&opcion);
}
void agregar(){
    Producto a;
    FILE *fp;
    fp=fopen("LASHORACIAS.dat", "ab+");
    if(fp==NULL){
        printf("No se pudo abrir el arhivo\n");
        return;
    }
    agregarPro(a,fp);
    fclose(fp);

}

void ordenamiento(){
    long cant;
    FILE *fp;
    Producto *a;
    fp=fopen("LASHORACIAS.dat", "rb");
    if(fp==NULL){
        printf("Error al abrir archivo\n");
    }

    fseek(fp,0,SEEK_END);
    cant=ftell(fp)/sizeof(Producto);
    rewind(fp);
    if(cant<2){
        fclose(fp);
        return;
    }

    a=(Producto*) malloc(cant * sizeof(Producto));
    if(a==NULL){
        printf("Sin memorira\n");
        fclose(fp);
        return;
    }

    fread(a,sizeof(Producto),cant,fp);
    fclose(fp);
    ordenar(a,cant);

    fp=fopen("LASHORACIAS.dat", "wb");
    if(fp==NULL){
        printf("Error\n");
        free(a);
        return;
    }
    fwrite(a,sizeof(Producto),cant,fp);
    fclose(fp);

    free(a);
}
void ordenar(Producto a[],long cant){
    long cota=cant-1;
    int i,k=1;
    Producto aux;
    while(k!=-1){
        k=-1;
        for(i=0;i<cota;i++){
            if(a[i].idProducto > a[i+1].idProducto){
                aux=a[i];
                a[i]=a[i+1];
                a[i+1]=aux;
                k=i;
            }
        }
        cota=k;
    }
}

void agregarPro(Producto a,FILE *fp){
    char condicion;
    do{
        printf("  PRODUCTO NUEVO\n");
        printf("Ingrese id del producto: ");scanf("%lld", &a.idProducto);
        while(getchar() != '\n');
        printf("Ingrese nombre del producto: ");fgets(a.nombre_producto,sizeof(a.nombre_producto),stdin);a.nombre_producto[strcspn(a.nombre_producto, "\n")]='\0';
        printf("Ingrese precio chileno: ");scanf("%f",&a.precio);
        printf("Ingrese porcentaje del producto: ");scanf("%f", &a.porcentaje);
        convertidor(a);
        fwrite(&a,sizeof(Producto),1,fp);
        
        printf("Desea seguir cargando S/N: ");
        scanf(" %c", &condicion);
    } while (condicion != 'N' && condicion != 'n');
    
}


void convertidor(Producto &a){
    int i;
    float convertir,total;

    a.precio_costo=a.precio * A;
    a.precio_total=a.precio_costo + (a.precio_costo * a.porcentaje / 100);
    
}

void muestra(){
    FILE *fp;
    Producto a;
    fp=fopen("LASHORACIAS.dat", "rb");
    if(fp==NULL){
        printf("No se pudo abrir el archivo");
        return;
    }

    printf("%-30s %-30s %-30s %-30s\n","CODIGO", "NOMBRE","PRECIO COSTO","PRECIO TOTAL");
    printf("--------------------------------------------------------------------------------------------------------\n");

    while(fread(&a,sizeof(Producto),1,fp)==1){
        printf("%-30lld %-30s $%-30.2f $%-30.2f\n",a.idProducto,a.nombre_producto,a.precio_costo,a.precio_total);
    }
    printf("--------------------------------------------------------------------------------------------------------\n\n");
    fclose(fp);
}

void eliminar(){
    int encontrado=0;
    long long id;

    printf("Ingrese codigo que desea eliminar: ");
    scanf("%ld",&id);

    buscarCodigoEliminar(id,encontrado);
    if(encontrado!=1){
        printf("No se encontro el codigo\n");
    }
    else{
        printf("\nSE ELIMINO CON EXITO\n\n");
    }
}

void buscarCodigoEliminar(long long id,int &encontrado){
    Producto a;
    FILE *fp,*fp1;

    fp=fopen("LASHORACIAS.dat", "rb");

    if(fp==NULL){
        printf("No se pudo abrir el archivo\n");
        return;
    }

    fp1=fopen("LASHORACIASACT.dat","wb");

    if(fp1==NULL){
        printf("No se pudo abrir el archivo auxiliar\n");
        return;
    }

    while(fread(&a,sizeof(Producto),1,fp)==1){
        if(a.idProducto != id){
            fwrite(&a,sizeof(Producto),1,fp1);
        }
        else{
            encontrado=1;
        }
    }

    fclose(fp);
    fclose(fp1);

    if(encontrado==1){
        remove("LASHORACIAS.dat");
        rename("LASHORACIASACT.dat","LASHORACIAS.dat");
    }
    else{
        remove("LASHORACIASACT.dat");
    }
}
void actualizar(){
    int bandera=0;
    long long id;
    float precio,por;

    printf("Ingrese codigo a actualizar: ");
    scanf("%lld",&id);
    printf("Ingrese precio nuevo y porcentaje nuevo: ");
    scanf("%f %f",&precio,&por);

    buscarCod(id,precio,por,bandera);

    if(bandera!=1){
        printf("No se encontro el codigo\n");
    }
    else{
        printf("\nPRODUCTO ACTUALIZADO\n\n");
    }
}
void buscarCod(long long id,float precio,float por,int &bandera){
    Producto a;
    FILE *fp;
    fp=fopen("LASHORACIAS.dat", "r+b");
    if(fp==NULL){
        printf("Error al abrir el archivo\n");
        return;
    }

    while(bandera ==0 && fread(&a,sizeof(Producto),1,fp)==1){
        if(a.idProducto==id){
            bandera=1;
            a.precio=precio;
            a.porcentaje=por;
            convertidor(a);
            fseek(fp,-(long)sizeof(Producto),SEEK_CUR);
            fwrite(&a,sizeof(Producto),1,fp);
        }
    }
    fclose(fp);
}