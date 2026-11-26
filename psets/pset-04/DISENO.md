# Diseño

1. **Contenedores de entidades:** enemigos y proyectiles viven en
   `std::vector<std::unique_ptr<...>>`. El vector permite recorrerlos
   polimórficamente por sus bases y permite borrar varios elementos de forma
   segura con `erase(remove_if(...), end())`. Una lista también podría hacerlo,
   pero exigiría iteradores adicionales para el borrado masivo que se necesita.

2. **Candado de la cola:** `ColaDeComandos` protege el vector que contiene las
   teclas pendientes. Cada operación toma `std::lock_guard<std::mutex>`, así que
   lectura y escritura del vector quedan excluidas mutuamente. Sin el candado,
   dos hilos podrían leer o modificar el mismo vector simultáneamente, causando
   pérdida de teclas, carreras o corrupción.

3. **Propiedad con `unique_ptr`:** todas las entidades compartidas por juego
   tienen un único dueño, el `Juego`, mediante `std::unique_ptr`. La propiedad
   compartida no corresponde: no hay observadores que deban extender la vida de
   un enemigo o proyectil. `unique_ptr` expresa esa propiedad y permite
   polimorfismo sin llamadas manuales a `delete`.
