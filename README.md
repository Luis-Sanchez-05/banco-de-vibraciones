# Banco de Pruebas para Análisis de Vibraciones - Mantenimiento Predictivo

## Descripción
Banco de pruebas motorizado diseñado para simular fallas mecánicas comunes, como el desbalanceo en máquinas rotativas, con el objetivo de identificar su firma característica mediante análisis de vibraciones, aplicando técnicas utilizadas en el mantenimiento predictivo industrial.

## Objetivo
Demostrar el principio de detección de fallas mediante el análisis espectral de vibraciones (FFT), integrando diseño mecánico, instrumentación electrónica y procesamiento digital de señales.

## Herramientas utilizadas
- SolidWorks (diseño mecánico y análisis FEA)
- Arduino (adquisición de datos con MPU6050)
- Python (procesamiento de señales y FFT)
- MATLAB (modelado dinámico del rotor)

## Estado del proyecto
🚧 En desarrollo — Fase 1: banco funcional y comparación entre condición sana y condición con desbalanceo.

## Estructura del repositorio

```text
/
├── SolidWorks/      → Modelos CAD y ensamblajes
├── Arduino/         → Código de adquisición de datos
├── Python/          → Scripts para análisis de vibraciones
├── MATLAB/          → Modelo dinámico del rotor
└── Docs/            → Documentación y referencias
```

## Proceso de Diseño

### Boceto conceptual inicial

Antes de comenzar el modelado CAD, se elaboró un boceto conceptual a mano con el propósito de definir la disposición general de los principales componentes del banco de pruebas, incluyendo el motor, el eje, los soportes de rodamientos y el disco de desbalanceo.

<p align="center">
  <img src="SolidWorks/boceto-conceptual.jpg" width="700">
</p>

### Modelado CAD en SolidWorks 

Con base en el boceto conceptual, se desarrolló el modelo tridimensional del banco de pruebas utilizando SolidWorks. Durante esta etapa se realizaron diversas iteraciones del diseño con el objetivo de mejorar la distribución de los componentes, incrementar la rigidez estructural y facilitar el proceso de fabricación y ensamblaje.

La siguiente tabla resume las principales modificaciones realizadas en cada versión del ensamblaje.

| Versión | Vista previa | Cambios realizados | Motivo |
|---------|--------------|--------------------|--------|           
|Versión 1|<img src="SolidWorks/Ensamblaje-1.png" width="400">|Se realizó el primer ensamblaje del banco de pruebas. La base del motor y los soportes de los rodamientos eran piezas independientes. | Esta versión sirvió para comprobar que todos los componentes encajaran correctamente y tener una primera idea del diseño.|
|Versión 2|<img src="SolidWorks/Ensamblaje-2.png" width="500">|Se cambiaron los soportes de los rodamientos por soportes comerciales. | Se tomó esta decisión porque es más fácil conseguir este tipo de soportes en el mercado que fabricarlos con impresión 3D. |
|Versión 3|<img src="SolidWorks/Ensamblaje-final.png" width="400">|Se unificó la base del motor y los soportes de los rodamientos en una sola pieza. | El cambio se realizó para darle mayor estabilidad al banco de pruebas, dejando el espacio necesario para que el disco pudiera girar libremente.|

### Análisis estatico de la base (Solidworks Simulation)

Se realizó un estudio estático en SolidWorks Simulation para revisar 
que la base soportara el peso del conjunto motor-eje-disco sin 
deformarse ni fallar. Se aplicó la fuerza correspondiente al peso del 
conjunto acoplador-eje-disco (masa remota de 99.13 g ≈ 0.97 N), ubicada 
en su centro de masa real, con la base fijada por la parte de abajo, 
simulando que está atornillada a la mesa.

**Que se considere en el estudio**
- Material: pino
- Cargas: peso del motor, soportes de rodamientos, el eje + disco.
- La base se fijó por la parte de abajo, simulando que esta atornillada a la mesa

**Resultados:**

- Esfuerzo máximo: 2,477.5 N/m² (≈ 0.0025 MPa)

<img src="SolidWorks/analisis-estatico(tensiones).png" width="450">

- Desplazamiento máximo: 8.46 × 10⁻⁶ mm

<img src="SolidWorks/analisis-estatico(desplazamientos).png" width="450">

- Deformación unitaria máxima: 2.01 × 10⁻⁷

<img src="SolidWorks/analisis-estatico(deformaciones).png" width="450">

- Factor de seguridad mínimo: 14,127

<img src="SolidWorks/analisis-estatico(factor-de-seguridad).png" width="450">

Todos los resultados muestran que la estructura soporta las cargas de 
operación con un margen de seguridad muy amplio (factor de seguridad 
mínimo de 14,127), sin riesgo de deformación ni falla que afecte la 
alineación del eje. El punto de mayor esfuerzo y deformación se 
concentra consistentemente en el chaflán de la base, una zona típica 
de concentración de esfuerzos por el cambio de geometría.

### Análisis De Estudio de Frecuencia 

Para aproximar mejor el comportamiento dinámico real del sistema, se 
agregó una masa remota sobre las chumaceras, representando el conjunto 
acoplador + eje + disco, en lugar de analizar únicamente la base como 
pieza aislada.

**Modo 1 — 4,851.5 Hz**

Este estudio incluyó una masa remota sobre las chumaceras, representando 
el conjunto acoplador + eje + disco, para aproximar mejor el 
comportamiento dinámico real del sistema completo (no solo la base 
aislada). La primera frecuencia natural obtenida es de 4,851.5 Hz, muy 
por encima del rango de operación del banco (1 - 5.83 Hz, equivalente 
a 60-350 RPM). Esto confirma que no existe riesgo de resonancia dentro 
del rango de velocidades de trabajo, incluso considerando el efecto 
inercial del eje y el disco.

<img src="SolidWorks/estudio-frecuencia(modal1).png" width="700">

**Modo 2 — 5,740.9 Hz**

El segundo modo de vibración presenta un patrón de deformación similar 
al primero, concentrado en la zona del chaflán de la base. Al igual que 
en el Modo 1, esta frecuencia está muy por encima del rango de operación 
del banco (1 - 5.83 Hz), por lo que tampoco representa riesgo de 
resonancia.

<img src="SolidWorks/estudio-frecuencia(modal2).png" width="700">

**Modo 3 — 6,586.7 Hz**

El tercer modo muestra un patrón de deformación distinto a los 
anteriores, concentrado en la ranura superior de la base, con mayor 
deformación general en toda la superficie superior de la pieza. Esta 
frecuencia también está muy por encima del rango de operación del 
banco (1 - 5.83 Hz), sin riesgo de resonancia.

<img src="SolidWorks/estudio-frecuencia(modal3).png" width="700">

**Modo 4 — 7,354.8 Hz**

El cuarto modo muestra una deformación concentrada específicamente en 
la zona del soporte del motor, con el resto de la base prácticamente 
sin movimiento. Esto sugiere una flexión localizada de esa sección, 
consistente con ser la parte más esbelta de la estructura. Esta 
frecuencia también está muy por encima del rango de operación del 
banco (1 - 5.83 Hz), sin riesgo de resonancia.

<img src="SolidWorks/estudio-frecuencia(modal4).png" width="700">

**Modo 5 — 8,000.4 Hz**

El quinto modo presenta deformación concentrada en la zona del soporte 
del motor, con un patrón combinado de flexión y torsión. Esta frecuencia 
también está muy por encima del rango de operación del banco.

<img src="SolidWorks/estudio-frecuencia(modal5).png" width="700">

### Conclusión del estudio de frecuencias

Los 5 primeros modos de vibración de la estructura (incluyendo la masa 
remota del conjunto acoplador-eje-disco) se encuentran entre 4,851.5 Hz 
y 8,000.4 Hz, muy por encima del rango de operación del banco de pruebas 
(1 - 5.83 Hz, equivalente a 60-350 RPM). Esto confirma que no existe 
riesgo de resonancia estructural durante la operación normal del banco, 
incluso considerando el peso e inercia del eje y el disco de 
desbalanceo.

## Lista de Materiales

| Componente | Cantidad | Especificación | Proveedor | Precio aprox. |
|------------|----------|----------------|-----------|---------------|
| Motorreductor DC  | 1 | JGA25-370, 12V, 60-350 RPM, con encoder | MercadoLibre | $226.49 |
| Acelerómetro/Giroscopio | 1 | MPU6050 (GY-521) | MercadoLibre | $106.04 |
| Driver de motor | 1 | Módulo Puente H L298N | MercadoLibre | $65.00 |
| Chumaceras (rodamiento de piso) | 2 | KP08, eje de 8mm | MercadoLibre | $141.50 (par) |
| Acoplador flexible | 1 | 4mm x 8mm | Amazon | $182.25 |
| Eje de transmisión | 1 | Varilla de acero, 8mm x 40cm | MercadoLibre | $119.00 |
| Kit Arduino | 1 | Elegoo UNO Conjunto Medio | Amazon | $999.99 |
| Multímetro digital | 1 | AstroAI AM33D | Amazon | $193.70 |
| Kit de soldadura | 1 | 80W, temperatura regulable, 13 en 1 | Amazon | $349.99 |
| Disco de desbalanceo | 1 | MDF, 8cm diámetro | Local | [precio] |
| Base | 1 | MDF, [medidas] | Local | [precio] |
| Tornillos/tuercas M4 | Varios | Para masa desbalanceadora | Ya disponibles | — |

**Costo total aproximado: $2,383.96MXN**

*Nota: se priorizaron componentes económicos y de fácil disponibilidad en 
México, manteniendo un presupuesto ajustado apropiado para un proyecto 
estudiantil, sin sacrificar la funcionalidad necesaria para validar el 
concepto de detección de fallas por vibración.*

