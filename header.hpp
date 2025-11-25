#ifndef HEADER_HPP
#define HEADER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>//For storing the username mapped to usernode and fast loopups
#include <queue>     //for BFS in degrees of separation and min heap
#include <unordered_set>//for storing friends and O(1) lookups
#include <algorithm> //for inbuilt sort

using namespace std;

//Post structure to store post data
struct Post{
    string content;
    long timestamp;

    Post(string c="", long t=0) { content=c; timestamp=t; }
};

//AVL Tree Node for storing posts
class PostNode{
public:
    Post post;
    PostNode* left, *right;
    int height;
    
    PostNode(const Post& p);
};

//AVL Tree class for managing posts
class AVLTree{
private:
    PostNode* root;
    
    int getHeight(PostNode* node);
    int getBalance(PostNode* node);
    void updateHeight(PostNode* node);
    PostNode* rightrotate(PostNode* y);
    PostNode* leftrotate(PostNode* x);
    PostNode* insertHelper(PostNode* node, Post p);
    void inOrder(PostNode* node, int& count, int n, vector<Post>& results);
    
public:
    AVLTree();
    void insert(Post p);
    void recentPosts(int n, vector<Post>& results);
};

//User Node class representing a user in the social network
class UserNode{
public:
    string username;        //Username can not contain spaces, must be a single word
    unordered_set<UserNode*> friends;
    AVLTree userPosts;
    
    UserNode(string name);
};

//Main Social Network class
class SocialNet{
private:
    unordered_map<string, UserNode*> userMap;
    long timeTracker;//to track global post timestamps
    
    string normalize(string s);
    
public:
    SocialNet();
    void addUser(string username);
    void addFriend(string u1, string u2);
    void listFriends(string username);
    void DoS(string u1, string u2);
    void sggstFrnds(string username, int n);
    void addPost(string username, string content);
    void outputPosts(string username, int n);
};

#endif // HEADER_HPP