
import java.util.ArrayList;
import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;
import java.util.Queue;

public class dfsbfs {

    public static void dfsRecur(String root, HashMap<String, ArrayList<String>> adj, HashMap<String, Integer> vis) {

        vis.put(root, 1);

        System.out.println(root);
        System.out.println(" ");

        for (String i : adj.getOrDefault(root, new ArrayList<>())) {
            if (vis.get(i) != 1) {
                dfsRecur(i, adj, vis);
            }
        }
    }

    public static void bfs(HashMap<String, ArrayList<String>> adj, HashMap<String, Integer> vis, Queue<String> q){
        while(!q.isEmpty()){
            String user = q.peek();
            q.poll();
            System.out.println(user);

            vis.put(user, 1);

            for(String i : adj.getOrDefault(user, new ArrayList<>())){
                if(vis.get(i) != 1){
                    q.add(i);
                }
            }
        }
    }

    public static void main(String[] Args) {
        HashMap<String, ArrayList<String>> graph = new HashMap<>();
        graph.put("A", new ArrayList<>(List.of("B", "C")));
        graph.put("B", new ArrayList<>(List.of("A", "D", "E")));
        graph.put("C", new ArrayList<>(List.of("A", "F")));
        graph.put("D", new ArrayList<>(List.of("B", "G")));
        graph.put("E", new ArrayList<>(List.of("B")));
        graph.put("F", new ArrayList<>(List.of("C", "H")));
        graph.put("G", new ArrayList<>(List.of("D")));
        graph.put("H", new ArrayList<>(List.of("F")));

        HashMap<String, Integer> dfsvis = new HashMap<>();
        dfsvis.put("A", 0);
        dfsvis.put("B", 0);
        dfsvis.put("C", 0);
        dfsvis.put("D", 0);
        dfsvis.put("E", 0);
        dfsvis.put("F", 0);
        dfsvis.put("G", 0);
        dfsvis.put("H", 0);

        System.out.println("DFS");
        dfsRecur("A", graph, dfsvis);


        HashMap<String, Integer> bfsvis = new HashMap<>();
        bfsvis.put("A", 0);
        bfsvis.put("B", 0);
        bfsvis.put("C", 0);
        bfsvis.put("D", 0);
        bfsvis.put("E", 0);
        bfsvis.put("F", 0);
        bfsvis.put("G", 0);
        bfsvis.put("H", 0);

        System.out.println("BFS");

        Queue<String> q = new LinkedList<>();
        q.add("A");
        bfs(graph, bfsvis, q);
    }
}
