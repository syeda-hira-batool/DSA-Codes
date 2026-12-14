int adj[100][100]

void addEdge(int u, int v, int w){
	adj[u][v] = w;
	adj[v][u] = w;
}

int minDis(int dist[], bool done[]){
	int min = INF;
	int index = -1;
	
	for(int v=0; v<V; v++){
		if(!done && dist[v] < min){
			min = dist[v];
			index = v;
		}
	}
	
	return index;
}

void disjistra(int src){
	int dist[V];
	bool done[V];
	
	for(int i=0; i<V; i++){
		dist[i] = INF;
		done[i] = false;
	}
	
	dist[src] = 0;
	
	for(int count =0; count<V-1; count++){
		int u = minDis(dist, done);
		done[u] = true;
		for(int v=0; v<V; v++){
			if(!done && graph[u][v]!= 1 && dist[u] + graph[u][v] < dist[v]){
				dist[v] = dist[u] + graph[u][v];
			}		
		}
		
	}
	
	cout << "Vertex distance from source: " << endl;
	for(int i=0; i<V; i++){
		cout << i << " " << dist[i] << " ";
	}
	cout << endl;
}

