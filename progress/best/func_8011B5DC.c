double func_8011B670(void);
double fabs(double); double sqrt(double);
double func_8011B5DC(double x) { double r;
 if(fabs(x)>1.0) return 0.0;
 r=sqrt(1.0-x*x);
 if(r==0.5) return (0.5<x)?1.0:2.0;
 return func_8011B670();
}
