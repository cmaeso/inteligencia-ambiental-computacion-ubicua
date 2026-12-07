// Generado automáticamente. Entradas en este orden:
//   x[0] = horas_desde_anterior
//   x[1] = duracion_llenado_min
//   x[2] = rebotes_flotador
//   x[3] = bloqueado
//   x[4] = t_max_media_c
//   x[5] = humedad_media_pct
//   x[6] = viento_medio_ms
//   x[7] = lluvia_mm
//   x[8] = evap_esperada_mm_dia
//   x[9] = perdida_observada_mm_dia
//   x[10] = exceso_mm_dia
//   x[11] = hora_del_dia
//   x[12] = fin_de_semana
// Devuelve: 0=normal, 1=uso_intenso, 2=lavado_filtro, 3=fuga, 4=fallo
int clasificarCiclo(const float* x) {
  if (x[1] <= 57.4500f) {  // duracion_llenado_min
    if (x[1] <= 21.8500f) {  // duracion_llenado_min
      if (x[10] <= 4.1950f) {  // exceso_mm_dia
        if (x[10] <= 2.3250f) {  // exceso_mm_dia
          if (x[8] <= 3.7050f) {  // evap_esperada_mm_dia
            return 0;  // normal
          } else {
            return 0;  // normal
          }
        } else {
          if (x[7] <= 1.7500f) {  // lluvia_mm
            return 1;  // uso_intenso
          } else {
            return 3;  // fuga
          }
        }
      } else {
        if (x[10] <= 7.6750f) {  // exceso_mm_dia
          if (x[8] <= 4.3900f) {  // evap_esperada_mm_dia
            return 3;  // fuga
          } else {
            return 1;  // uso_intenso
          }
        } else {
          if (x[2] <= 4.5000f) {  // rebotes_flotador
            return 3;  // fuga
          } else {
            return 3;  // fuga
          }
        }
      }
    } else {
      if (x[11] <= 9.5000f) {  // hora_del_dia
        return 3;  // fuga
      } else {
        if (x[2] <= 2.5000f) {  // rebotes_flotador
          if (x[5] <= 72.5000f) {  // humedad_media_pct
            return 2;  // lavado_filtro
          } else {
            return 2;  // lavado_filtro
          }
        } else {
          if (x[10] <= 16.5750f) {  // exceso_mm_dia
            return 2;  // lavado_filtro
          } else {
            return 2;  // lavado_filtro
          }
        }
      }
    }
  } else {
    return 4;  // fallo
  }
}
