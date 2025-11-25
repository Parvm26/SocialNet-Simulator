#include "header.hpp"
#include <iostream>
using namespace std;

bool compareCandidates(const pair<UserNode*, int>& a, const pair<UserNode*, int>& b){
    if(a.second!=b.second){             //custom operator to sort by mutual friends desc, then username asc
        return a.second>b.second;       
    }
    return a.first->username<b.first->username;
}

//PostNode implementation
PostNode::PostNode(const Post& p){
    post=p;
    left=nullptr;
    right=nullptr;
    height=1;
}

//UserNode implementation
UserNode::UserNode(string name){
    username=name;
}

//AVL Tree class implementation
int AVLTree::getHeight(PostNode* node) {
    if(node==nullptr) return 0;
    return node->height;
}

int AVLTree::getBalance(PostNode* node) {
    if(node==nullptr) return 0;
    return getHeight(node->left)-getHeight(node->right);
}

PostNode* AVLTree::rightrotate(PostNode* y) {
    PostNode* x=y->left;
    PostNode* T2=x->right;
    
    x->right=y;
    y->left=T2;

    y->height=max(getHeight(y->left),getHeight(y->right))+1;
    x->height=max(getHeight(x->left),getHeight(x->right))+1;
    
    return x;
}

PostNode* AVLTree::leftrotate(PostNode* x){
    PostNode* y=x->right;
    PostNode* T2=y->left;

    y->left=x;
    x->right=T2;

    x->height=max(getHeight(x->left),getHeight(x->right))+1;
    y->height=max(getHeight(y->left),getHeight(y->right))+1;
    
    return y;
}

PostNode* AVLTree::insertHelper(PostNode* node, Post p) {
    if(node==nullptr) {
        return new PostNode(p);
    }

    if(p.timestamp > node->post.timestamp) {
        node->left=insertHelper(node->left, p);
    } else {
        node->right=insertHelper(node->right, p);
    }

    if(node!=nullptr) {
        node->height= 1+max(getHeight(node->left), getHeight(node->right));
    }

    int balance=getBalance(node);
    
    //LL Case
    if (balance>1 && p.timestamp > node->left->post.timestamp) {
        return rightrotate(node);
    }

    //RR Case
    if (balance<-1 && p.timestamp < node->right->post.timestamp) {
        return leftrotate(node);
    }
    
    //LR Case
    if (balance>1 && p.timestamp < node->left->post.timestamp) {
        node->left = leftrotate(node->left);
        return rightrotate(node);
    }
    
    // RL Case
    if (balance<-1 && p.timestamp > node->right->post.timestamp) {
        node->right = rightrotate(node->right);
        return leftrotate(node);
    }
    
    return node;
}

void AVLTree::inOrder(PostNode* node, int& count, int n, vector<Post>& results) {
    if (node==nullptr || (n != -1 && count >= n)) return;
    
    inOrder(node->left, count, n, results); //left

    if(n==-1 || count<n){                   //root
        results.push_back(node->post);
        count++;}

    inOrder(node->right, count, n, results);//right
}

AVLTree::AVLTree(){root=nullptr;}

void AVLTree::insert(Post p) {
    root=insertHelper(root, p);
}

void AVLTree::recentPosts(int n, vector<Post>& results) {
    int count=0;
    inOrder(root, count, n, results);
}

// SocialNet class implementation
SocialNet::SocialNet(){ timeTracker=0; }      //initialize the global post counter

string SocialNet::normalize(string s){
    for(char& c : s){ c=tolower(c); }         //to account for case insensitivity, convert all entries to lowercase
    return s;
}

void SocialNet::addUser(string username) {
    username=normalize(username);
    
    if(username.empty()){
        cout<<"Error: Username cannot be empty"<<endl;//username can't be empty string
        return;
    }
    
    if (userMap.find(username)!=userMap.end()) {//unique usernames
        cout<< "User already exists"<<endl;
        return;
    }
    
    
    UserNode* newUser=new UserNode(username);
    userMap[username]=newUser;
    cout<< "User "<<username<<" added successfully"<<endl;
}

void SocialNet::addFriend(string u1, string u2) {
    u1=normalize(u1);
    u2=normalize(u2);
    
    if(userMap.find(u1)==userMap.end()){
        cout<< "User "<<u1<< " does not exist"<<endl;
        return;
    }
    if(userMap.find(u2)==userMap.end()){
        cout<< "User "<<u2<< " does not exist"<<endl;
        return;
    }
    if(u1==u2){
        cout<<"Cannot add self as friend"<<endl;
        return;
    }
    
    UserNode* node1=userMap[u1];
    UserNode* node2=userMap[u2];

    // Check if already friends
    if(node1->friends.find(node2)!=node1->friends.end()){
        cout<<"Users are already friends"<<endl;
        return; 
    }
    
    node1->friends.insert(node2);
    node2->friends.insert(node1);
    
    cout<<u1<<" and "<<u2<<" are now friends."<<endl;
}

void SocialNet::listFriends(string username){
    username=normalize(username);
    
    if(userMap.find(username)==userMap.end()){
        cout<<"User "<<username<<" does not exist"<<endl;
        return;
    }
    
    UserNode* user=userMap[username];
    vector<string> friendNames;
    
    for(UserNode* f : user->friends){
        friendNames.push_back(f->username);
    }
    
    sort(friendNames.begin(), friendNames.end());//sort in alphabetical order
    
    cout<<"Friends of "<<username<<" are :"<<endl;
    for(const string& name : friendNames) {
        cout<<name<<endl;
    }
}

void SocialNet::DoS(string u1, string u2){
    u1=normalize(u1);
    u2=normalize(u2);
    
    if(userMap.find(u1)==userMap.end()){
        cout<<"User "<<u1<<" does not exist"<<endl;
        return;
    }

    if(userMap.find(u2)==userMap.end()){
        cout<<"User "<<u2<<" does not exist"<<endl;
        return;
    }
    
    if(u1 == u2){
        cout<<"Degrees of separation: 0"<<endl;
        return; }
    
    UserNode* startNode=userMap[u1];
    UserNode* endNode=userMap[u2];
    
    queue<pair<UserNode*, int>> q;
    unordered_set<UserNode*> visited;//to track visited nodes
    
    q.push({startNode, 0});
    visited.insert(startNode);
    
    while (!q.empty()) {                //BFS traversal to find shortest distance for degrees of separation
        UserNode* curr=q.front().first;
        int dist=q.front().second;
        q.pop();

        if(curr==endNode) {
            cout<<"Degrees of separation: "<<dist<<endl;
            return;
        }

        for (UserNode* friendNode : curr->friends) {
            if (visited.find(friendNode)==visited.end()) {
                visited.insert(friendNode);
                q.push({friendNode, dist+1});
            }
        }
    }
    
    cout<<"Degrees of separation: -1"<<endl;
}

void SocialNet::sggstFrnds(string username, int n){
    if(n==0) return;
    
    username=normalize(username);
    
    if(userMap.find(username)==userMap.end()){
        cout<<"User "<<username<<" does not exist"<<endl;
        return;
    }
    
    UserNode* user=userMap[username];
    unordered_map<UserNode*, int> candidates;
    unordered_set<UserNode*> currentFriends;
    
    currentFriends.insert(user);
    for(UserNode* f : user->friends) {
        currentFriends.insert(f);
    }

    for(UserNode* frnd : user->friends){
        for(UserNode* fof : frnd->friends){
            if(currentFriends.find(fof)==currentFriends.end()){
                candidates[fof]++;
            }
        }
    }

    vector<pair<UserNode*, int>> suggestions;
    for(auto& p : candidates){
        suggestions.push_back({p.first,p.second});
    }

    sort(suggestions.begin(),suggestions.end(),compareCandidates);//custom sorting function

    cout<<"Friend suggestions for "<<username<<":"<<endl;
    if(suggestions.empty()){
        cout<<"No suggestions available"<<endl;
        return;
    }
    for(int i=0;i<n&&i<(int)suggestions.size();++i){
        cout<<suggestions[i].first->username<<endl;
    }
}

void SocialNet::addPost(string username, string content) {
    username=normalize(username);
    content=normalize(content);
    
    if(userMap.find(username)==userMap.end()){
        cout<<"User "<<username<<" does not exist"<<endl;
        return;
    }
    
    UserNode* user=userMap[username];
    Post newPost(content, timeTracker++); //assign unique timestamp using global counter
    user->userPosts.insert(newPost);
    
    cout<<"Post added for "<<username<<endl;
}

void SocialNet::outputPosts(string username, int n){
    username=normalize(username);
    
    if(userMap.find(username)==userMap.end()){
        cout<<"User "<<username<<" does not exist"<<endl;
        return;
    }
    
    UserNode* user=userMap[username];
    vector<Post> results;
    user->userPosts.recentPosts(n, results);
    
    cout<<"Posts by "<<username<<":"<<endl;
    for(Post &p : results){
        cout<<p.content<<endl;
    }
}

void helper(){
    //List all the available commands and their input format
    cout<<"Available commands:"<<endl;
    cout<<" ADD_USER <username>"<<endl;
    cout<<" ADD_FRIEND <username1> <username2>"<<endl;
    cout<<" LIST_FRIENDS <username>"<<endl;
    cout<<" DEGREES_OF_SEPARATION <username1> <username2>"<<endl;
    cout<<" SUGGEST_FRIENDS <username> <n>"<<endl;
    cout<<" ADD_POST <username> <content>"<<endl;
    cout<<" OUTPUT_POSTS <username> <n>"<<endl;
    cout<<" EXIT"<<endl;// Exit the program
}

int main(){
    SocialNet network;
    string line;
    
    helper();
    cout<<endl;
    cout<<"Enter command: "<<endl;

    while(getline(cin, line)){
        if(line.empty()) continue;

        //Parsing using sstream
        stringstream ss(line);
        string command, arg1, arg2;
        string rest;
        
        ss>>command>>arg1>>arg2;
        
        for(char& c : command){c=toupper(c);} //commands work even when entered in any case

        //For ADD_POST, rest contains everything after arg1 (username)
        if(command=="ADD_POST") {
            stringstream ss2(line);
            string temp;
            ss2>>temp>>temp;  // Skip command and username
            getline(ss2, rest);   // Get everything else after removing leading spaces
            if(!rest.empty() && rest[0]==' '){
                rest=rest.substr(1);
            }
        }
        
        if (command.empty()) continue;
        
        if (command == "ADD_USER") {
            if(arg1.empty()){
                cout<<"Username required"<<endl;
                continue;
            }
            network.addUser(arg1);
        }
        else if(command=="ADD_FRIEND"){
            if(arg1.empty() || arg2.empty()){
                cout<<"Two usernames required"<<endl;
                continue;
            }
            network.addFriend(arg1, arg2);
        }
        else if(command=="LIST_FRIENDS"){
            if(arg1.empty()){
                cout<<"Username required"<<endl;
                continue;
            }
            network.listFriends(arg1);
        }
        else if(command=="DEGREES_OF_SEPARATION"){
            if(arg1.empty() || arg2.empty()){
                cout<<"Two usernames required"<<endl;
                continue;
            }
            network.DoS(arg1, arg2);
        }
        else if(command=="SUGGEST_FRIENDS"){
            if(arg1.empty() || arg2.empty()){
                cout<<"Username and n required"<<endl;
                continue;
            }
            int n=0;
            bool valid=true;
            for(char c : arg2) {
                if(!isdigit(c)) {
                    valid=false;
                    break;
                }
            }
            if(!valid){
                cout<<"Invalid number format"<<endl;
                continue;
            }
            n=stoi(arg2);
            network.sggstFrnds(arg1, n);
        }
        else if(command=="ADD_POST") {
            if(arg1.empty()){
                cout<<"Username required"<<endl;
                continue;
            }
            if(rest.empty()){
                cout<<"Post content cannot be empty"<<endl;
                continue;
            }
            network.addPost(arg1, rest);
        }
        else if(command=="OUTPUT_POSTS"){
            if(arg1.empty() || arg2.empty()){
                cout<<"Username and n required"<<endl;
                continue;
            }
            int n=0;
            bool valid=true;
            
            // Check if it's -1 or a positive number
            if(arg2=="-1") {
                n=-1;
            } else {
                for(char c : arg2) {
                    if(!isdigit(c)) {
                        valid = false;
                        break;
                    }
                }
                if(!valid){
                    cout<<"Invalid number format"<<endl;
                    continue;
                }
                n=stoi(arg2);
            }
            network.outputPosts(arg1, n);
        } else if (command=="EXIT") {
            cout<<"Exiting program"<<endl;
            break;
        } else {
            cout<<"Unknown command '"<<command<<"'"<<endl;
        }
    }
    return 0;
}