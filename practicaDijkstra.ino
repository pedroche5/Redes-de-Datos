// Implementación de Dijkstra en Arduino Uno
// Grafo con 6 nodos (A-F)

#define N 6
#define INF 9999

int graph[N][N] = {
  {0, 1, 4, INF, INF, INF}, // A
  {1, 0, INF, 2, INF, INF}, // B
  {4, INF, 0, 1, INF, INF}, // C
  {INF, 2, 1, 0, 3, 1},     // D
  {INF, INF, INF, 3, 0, INF}, // E
  {INF, INF, INF, 1, INF, 0}  // F
};

int leds[N] = {2, 3, 4, 5, 6, 7}; // Pines de LEDs A-F

void setup() {
  Serial.begin(9600);
  for(int i=0;i<N;i++) pinMode(leds[i], OUTPUT);

  int start = 0; // Nodo A
  int end = 4;   // Nodo E
  dijkstra(start, end);
}

void loop() {
  // nada aquí
}

void dijkstra(int start, int end) {
  int dist[N], prev[N];
  bool visited[N];

  for (int i=0;i<N;i++) {
    dist[i] = INF;
    visited[i] = false;
    prev[i] = -1;
  }

  dist[start] = 0;

  for (int i=0;i<N-1;i++) {
    int u = minDistance(dist, visited);
    visited[u] = true;

    for (int v=0;v<N;v++) {
      if (!visited[v] && graph[u][v] && graph[u][v] != INF && dist[u] + graph[u][v] < dist[v]) {
        dist[v] = dist[u] + graph[u][v];
        prev[v] = u;
      }
    }
  }

  Serial.print("Ruta más corta de ");
  Serial.print((char)(start+'A'));
  Serial.print(" a ");
  Serial.print((char)(end+'A'));
  Serial.print(": ");

  printPath(prev, end);
}

int minDistance(int dist[], bool visited[]) {
  int min = INF, min_index;
  for (int v=0; v<N; v++) {
    if (!visited[v] && dist[v] <= min) {
      min = dist[v];
      min_index = v;
    }
  }
  return min_index;
}

void printPath(int prev[], int j) {
  if (prev[j] == -1) {
    Serial.print((char)(j+'A'));
    digitalWrite(leds[j], HIGH);
    delay(500);
    return;
  }
  printPath(prev, prev[j]);
  Serial.print(" -> ");
  Serial.print((char)(j+'A'));
  digitalWrite(leds[j], HIGH);
  delay(500);
}
