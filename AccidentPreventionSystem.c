#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define INF 99999 //infinity value- to be used during shortest path
typedef struct Edge
{
	int dest,distance,risk_fact;
	int road_no;
	struct Edge *next;
}Edge;
typedef struct Vertex 
{
    int id;             
    char name[50];  //junction name    
    Edge *adjList;      
}Vertex;
typedef struct 
{
    int vertex;
    int cost;
}HeapNode;
typedef struct 
{
    HeapNode heap[100];
    int size;
}MinHeap;
typedef struct AccidentNode 
{
    int road_no;
    int count;
    struct AccidentNode *next;
}AccidentNode;
AccidentNode* accidentTable[100]; 
Vertex graph[100]; //adjacency list;
int rno=1; //number of roads
int hospitals[4]={0,10,11,12};
void addEdge(int src,int dest,int distance,int road_no,int rf) 
{
    Edge *newEdge=(Edge *)malloc(sizeof(Edge));
    newEdge->dest=dest;
    newEdge->distance=distance;
    if(rf==0)
	    newEdge->risk_fact=2; //default
    else
	    newEdge->risk_fact=rf;
    newEdge->road_no=road_no;
    newEdge->next=graph[src].adjList;
    graph[src].adjList=newEdge;

    //adding reverse edge since its a bidirectional road
    Edge *rev=(Edge *)malloc(sizeof(Edge));
    rev->dest=src;
    rev->distance=distance;
    if(rf==0)
            rev->risk_fact=2; //default
    else
            rev->risk_fact=rf;
    rev->road_no=road_no;
    rev->next=graph[dest].adjList;
    graph[dest].adjList=rev;
}
void initGraph()
{
	for(int i=0;i<=14;i++)
	{
		graph[i].id=i;
		graph[i].adjList=NULL;
		graph[i].name[0]='\0';
	}
	strcpy(graph[0].name,"Sunshine Hospital");
	strcpy(graph[1].name,"Microsoft Office");
	strcpy(graph[2].name,"Central Bus Station");
	strcpy(graph[3].name,"Central Park");
	strcpy(graph[4].name,"Lifestyle Villas");
	strcpy(graph[5].name,"Temple");
	strcpy(graph[6].name,"Hilltop Restaurant");
	strcpy(graph[7].name,"Prajay Homes");
	strcpy(graph[8].name,"Supermarket");
	strcpy(graph[9].name,"Police Station");
	strcpy(graph[10].name,"Trauma Care Center");
	strcpy(graph[11].name,"Inorbit Mall");
	strcpy(graph[12].name,"Yashoda Hospital");
	strcpy(graph[13].name,"Apollo Hospital");
}
void loadDefaultRoads()
{
	addEdge(0,1,3,rno++,3);
	addEdge(1,4,6,rno++,4);
	addEdge(1,2,5,rno++,6);
	addEdge(2,5,3,rno++,5);
	addEdge(2,11,8,rno++,8);
	addEdge(2,4,4,rno++,4);
	addEdge(2,3,6,rno++,6);
	addEdge(5,6,5,rno++,3);
	addEdge(3,6,3,rno++,7);
	addEdge(3,10,10,rno++,4);
	addEdge(3,8,4,rno++,5);
	addEdge(6,7,4,rno++,6);
	addEdge(11,10,2,rno++,4);
	addEdge(11,12,5,rno++,4);
	addEdge(7,8,5,rno++,7);
	addEdge(8,13,6,rno++,6);
	addEdge(8,9,3,rno++,3);
	addEdge(9,10,7,rno++,4);
}
int getVertexIdByName(char *name) 
{
    for(int i=0;i<14;i++) 
    {
        if(strcmp(graph[i].name,name)==0) 
	{
            return i; //vertex number
        }
    }
    return -1; //not found
}
int minDistance(int dist[],int visited[]) 
{
    int min=INF,min_index=-1;
    for(int v=0;v<14;v++) 
    {
        if(visited[v]==0 && dist[v]<min) 
	{
            min=dist[v];
            min_index=v;
        }
    }
    return min_index;
}
void shortestRoute(char *srcName,char *destName)
{
    int src=getVertexIdByName(srcName);
    int dest=getVertexIdByName(destName);
    if(src == -1 || dest == -1) {
        printf("Invalid source or destination name!\n");
        return;
    }
    int dist[14],visited[14],parent[14];
    for(int i=0;i<14;i++)
    {
        dist[i]=INF;
        visited[i]=0;
        parent[i]=-1;
    }
    dist[src]=0;
    // Dijkstra loop
    for(int count=0;count<13;count++) 
    {
        int u=minDistance(dist,visited);
        if(u==-1) 
		break;
        visited[u]=1;
        Edge *edge=graph[u].adjList;
        while(edge!=NULL) 
	{
            int v=edge->dest;
            if(!visited[v] && dist[u]+edge->distance < dist[v])
	    {
                dist[v]=dist[u]+edge->distance;
                parent[v]=u;
            }
            edge = edge->next;
        }
    }
    //Print result
    if(dist[dest]==INF) 
    {
        printf("No route exists from %s to %s.\n", srcName, destName);
        return;
    }
    printf("\nShortest distance from %s to %s = %d\n", srcName, destName, dist[dest]);
    printf("Route: ");
    //Print path in reverse, then reverse it again
    int path[100], idx=0;
    int crawl=dest;
    while(crawl!=-1) 
    {
        path[idx++]=crawl;
        crawl=parent[crawl];
    }
    for(int i=idx-1;i>=0;i--) 
    {
        printf("%s",graph[path[i]].name);
        if(i!=0) 
		printf(" -> ");
    }
    printf("\n\n\n");
}
//Functions for heap - to get the safest route
void swap(HeapNode *a,HeapNode *b) 
{
    HeapNode temp=*a;
    *a=*b;
    *b=temp;
}
void heapPush(MinHeap *h,int vertex,int cost) 
{
    h->heap[h->size].vertex=vertex;
    h->heap[h->size].cost=cost;
    int i=h->size;
    h->size++;
    //heapify up
    while(i!=0 && h->heap[(i-1)/2].cost > h->heap[i].cost) 
    {
        swap(&h->heap[i],&h->heap[(i-1)/2]);
        i=(i-1)/2;
    }
}
HeapNode heapPop(MinHeap *h) 
{
    HeapNode root=h->heap[0];
    h->heap[0]=h->heap[h->size - 1];
    h->size--;
    int i = 0;
    //heapify down
    while(1) 
    {
        int left=2*i+1;
        int right=2*i+2;
        int smallest=i;
        if(left<h->size && h->heap[left].cost<h->heap[smallest].cost)
            smallest = left;
        if(right<h->size && h->heap[right].cost<h->heap[smallest].cost)
            smallest = right;
        if(smallest==i) 
		break;
        swap(&h->heap[i],&h->heap[smallest]);
        i=smallest;
    }
    return root;
}
int heapEmpty(MinHeap *h) 
{
    return h->size==0;
}
void safestRoute(char *srcName,char *destName) 
{
    int src=getVertexIdByName(srcName);
    int dest=getVertexIdByName(destName);
    if(src==-1 || dest==-1)
    {
        printf("Invalid source or destination name!\n");
        return;
    }
    int cost[14],parent[14],visited[14];
    for(int i=0;i<14;i++)
    {
        cost[i]=INF;
        parent[i]=-1;
        visited[i]=0;
    }
    MinHeap pq;
    pq.size=0;
    cost[src]=0;
    heapPush(&pq,src,0);
    while(!heapEmpty(&pq)) 
    {
        HeapNode node=heapPop(&pq);
        int u=node.vertex;
        if(visited[u]) 
		continue;
        visited[u]=1;
        if (u==dest) 
		break;  // Early stop for efficiency
        Edge *edge=graph[u].adjList;
        while(edge!=NULL) 
	{
            int v=edge->dest;
            int edgeCost=edge->distance + (edge->risk_fact * 10); //calculating the safety cost = dist*(rf*10)
            int newCost=cost[u]+edgeCost;
            if(newCost<cost[v])
	    {
                cost[v]=newCost;
                parent[v]=u;
                heapPush(&pq,v,newCost);
            }
            edge=edge->next;
        }
    }
    if(cost[dest]==INF) 
    {
        printf("No route exists from %s to %s.\n", srcName, destName);
        return;
    }
    printf("\nSAFEST route from %s to %s\n", srcName, destName);
    printf("Total Safety Cost = %d\n", cost[dest]);
    //Print path
    int path[14],idx=0,crawl=dest;
    while(crawl!=-1) 
    {
        path[idx++]=crawl;
        crawl=parent[crawl];
    }
    printf("Route: ");
    for(int i=idx-1;i>=0;i--) 
    {
        printf("%s",graph[path[i]].name);
        if(i!=0) 
		printf(" -> ");
    }
    printf("\n\n\n");
}
int getroadnum(int src,int dest) 
{
    Edge *e=graph[src].adjList;
    while(e!=NULL) 
    {
        if(e->dest==dest) 
		return e->road_no;
        e=e->next;
    }
    return -1;
}
void incrementRiskFactor(int src,int dest) 
{
    Edge *e=graph[src].adjList;
    while(e!=NULL) 
    {
        if(e->dest==dest) 
	{
            e->risk_fact++;
            break;
        }
        e=e->next;
    }
    e=graph[dest].adjList;
    while(e!=NULL) 
    {
        if(e->dest==src) 
	{
            e->risk_fact++;
            break;
        }
        e=e->next;
    }
}
void recordAccidentInTable(int road_no) 
{
    int index=road_no%14;
    AccidentNode *temp=accidentTable[index];
    while(temp!=NULL) 
    {
        if(temp->road_no==road_no) 
	{
            temp->count++;
            return;
        }
        temp=temp->next;
    }
    AccidentNode *newNode=(AccidentNode*)malloc(sizeof(AccidentNode));
    newNode->road_no=road_no;
    newNode->count=1;
    newNode->next=accidentTable[index];
    accidentTable[index]=newNode;
}
void dijkstraDistance(int src,int dist[]) //to calculate the distances from source
{
    int visited[14];
    for (int i=0;i<14;i++) 
    {
        dist[i]=INF;
        visited[i]=0;
    }
    dist[src]=0;
    for(int count=0;count<13;count++) 
    {
        int u=minDistance(dist,visited);
        if (u==-1) 
		break;
        visited[u]=1;
        Edge *edge=graph[u].adjList;
        while(edge!=NULL)
	{
            int v=edge->dest;
            if(!visited[v] && dist[u]+edge->distance < dist[v])
                dist[v]=dist[u]+edge->distance;
            edge=edge->next;
        }
    }
}
int findNearestHospital(int src) 
{
    int dist[14];
    dijkstraDistance(src,dist);
    int nearest = hospitals[0];

    for (int i=1;i<4;i++) 
    {
        if(dist[hospitals[i]] < dist[nearest])
            nearest=hospitals[i];
    }
    return nearest;
}
void showTopRiskHotspots() {
    typedef struct {
        int road_no;
        int src;
        int dest;
        int risk;
    } RiskSpot;

    RiskSpot list[200];
    int idx = 0;

    // Scan every vertex
    for (int i = 0; i < 14; i++) {
        Edge *e = graph[i].adjList;
        while (e != NULL) {

            // Avoid duplicate reverse edges
            if (i < e->dest) {
                list[idx].road_no = e->road_no;
                list[idx].src = i;
                list[idx].dest = e->dest;
                list[idx].risk = e->risk_fact;
                idx++;
            }

            e = e->next;
        }
    }

    if (idx == 0) {
        printf("\nNo roads available.\n");
        return;
    }

    // Sort by highest risk
    for (int i = 0; i < idx - 1; i++) {
        for (int j = i + 1; j < idx; j++) {
            if (list[j].risk > list[i].risk) {
                RiskSpot temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    printf("\n========== TOP RISK-BASED HOTSPOTS ==========\n");

    int limit = (idx < 3 ? idx : 3);

    for (int i = 0; i < limit; i++) {
        printf("%d. %s -> %s  (Road No: %d)\n",
               i + 1,
               graph[list[i].src].name,
               graph[list[i].dest].name,
               list[i].road_no);

        printf("   Risk Factor: %d\n", list[i].risk);
    }

    printf("=============================================\n");
}

int roadExists(int src,int dest) 
{
    Edge *temp=graph[src].adjList;
    while(temp!=NULL) 
    {
        if(temp->dest==dest) 
	{
            return 1;   // road already exists
        }
        temp=temp->next;
    }
    return 0;   // road does NOT exist
}
int vertexExists(int v) 
{
    return(v>=0 && v<14 && graph[v].name[0]!='\0');
}
int main()
{
	initGraph();
	loadDefaultRoads();
	int choice,s,de,dis,x;
	char src[50],dest[50];
	for(int i=0;i<14;i++)
		accidentTable[i]=NULL; //initializing the accident hash table
	do
	{
		printf("------ROAD SAFETY SYSTEM------\nMenu: - \n1. Add Road\n2. Route Advisor\n3. Report Accident\n4. View Accident Prone Areas\n5. View Accident Records\n6. Exit\nEnter your choice: - ");
		scanf("%d",&choice);
		switch(choice)
		{
			case 1:printf("Enter the source junction number:");
			       scanf("%d",&s);
			       printf("Enter the destination junction number:");
                               scanf("%d",&de);
			       if(!(vertexExists(s) && vertexExists(de)))
			       {
				       printf("Source or destination doesnot exist. Cannot proceed further.\n");
				       break;
			       }
			       if(roadExists(s,de))
			       {
				       printf("Road already exist between the given junctions.\n");
				       break;
			       }
			       else
			       {
				       printf("Enter the distance between source and destination:");
			       	       scanf("%d",&dis);
			       	       addEdge(s,de,dis,rno++,0);
				       break;
			       }
			case 2:printf("Enter the name of the source:");
			       scanf(" %[^\n]s",src);
			       printf("Enter the name of the destination:");
			       scanf(" %[^\n]s",dest);
			       printf("What's your priority?\n1. Shortest\n2. Safest\n");
			       scanf("%d",&x);
			       if(x==1)
				       shortestRoute(src,dest);
			       else
				       safestRoute(src,dest);
			       break;
			case 3:printf("Enter the name of the source:");
                               scanf(" %[^\n]s",src);
                               printf("Enter the name of the destination:");
                               scanf(" %[^\n]s",dest);
			       s=getVertexIdByName(src);
			       de=getVertexIdByName(dest);
			       if(!roadExists(s,de))
                               {
                                       printf("No road exist between the given junctions.\n");
                                       break;
                               }
			       incrementRiskFactor(s,de);
			       int road_no=getroadnum(s,de);
			       recordAccidentInTable(road_no);
			       FILE *fp = fopen("accident_history.txt","a");
			       fprintf(fp,"%d %s %s\n",road_no,src,dest);
			       fclose(fp);
			       printf("Accident successfully recorded.\n");
			       int nearest = findNearestHospital(s);
			       printf("\nNearest Hospital: %s\n", graph[nearest].name);
			       printf("\nEMERGENCY CONTACTS:\n");
			       printf("Ambulance: 108\n");
			       printf("Police:    100\n");
			       printf("Fire:      101\n\n\n");
			       break;
			case 4:showTopRiskHotspots();
			       break;
			case 6:break; 
			default:printf("Invalid choice. Enter again...\n");
				break;
		}
	}while(choice!=6);
	return 0;
}
