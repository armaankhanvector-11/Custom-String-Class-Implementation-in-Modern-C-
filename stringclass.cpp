#include<iostream>
using namespace std;

class String
{
	char *a;

	public:

	friend ostream& operator<<(ostream& out,const String& obj);
	friend istream& operator>>(istream& in,String& obj);

	//////////// default constructor ////////

	String()
	{
		a=new char[1];
		a[0]='\0';
	}

	~String()
	{
		delete[] a;
	}

	/////////// parameterized constructor ////////

	String(const char *p)
	{
		int i,j;
		for(i=0;p[i]!='\0';i++);

		a=new char[i+1];

		for(j=0;j<i;j++)
			a[j]=p[j];

		a[j]='\0';
	}

	////////// copy constructor ////////////

	String(const String &obj)
	{
		int i,j;
		for(i=0;obj.a[i]!='\0';i++);

		a=new char[i+1];

		for(j=0;j<i;j++)
			a[j]=obj.a[j];

		a[j]='\0';
	}

	////////// assignment operator ///////

	String& operator=(const String &obj)
	{
		if(this==&obj)
			return *this;

		int i,j;
		for(i=0;obj.a[i]!='\0';i++);

		char *temp=new char[i+1];

		for(j=0;j<i;j++)
			temp[j]=obj.a[j];

		temp[j]='\0';

		delete[] a;
		a=temp;

		return *this;
	}

	////////// addition operator //////////

	String operator+(const String &obj) const
	{
		int i,j,p,m,o;
		String temp;

		for(i=0;a[i]!='\0';i++);
		for(j=0;obj.a[j]!='\0';j++);

		p=i+j;

		char *ptr=new char[p+1];

		for(m=0;a[m]!='\0';m++)
			ptr[m]=a[m];

		for(o=0;obj.a[o]!='\0';m++,o++)
			ptr[m]=obj.a[o];

		ptr[m]='\0';

		delete[] temp.a;
		temp.a=ptr;

		return temp;
	}

	////////// subscript operator //////////

	char& operator[](int i)
	{
		return a[i];
	}

	//////// comparison operators //////////

	bool operator<(const String& obj) const
	{
		int i;

		for(i=0;a[i]!='\0' && obj.a[i]!='\0';i++)
		{
			if(a[i]!=obj.a[i])
				return a[i]<obj.a[i];
		}

		return a[i]<obj.a[i];
	}

	bool operator>(const String& obj) const
	{
		return obj<*this;
	}

	bool operator<=(const String& obj) const
	{
		return !(*this>obj);
	}

	bool operator>=(const String& obj) const
	{
		return !(*this<obj);
	}

	bool operator!=(const String& obj) const
	{
		return !(*this==obj);
	}

	bool operator==(const String& obj) const
	{
		int i;

		for(i=0;a[i]!='\0' && obj.a[i]!='\0';i++)
		{
			if(a[i]!=obj.a[i])
				return false;
		}

		return a[i]==obj.a[i];
	}

	///// friend function declarations ////////

	friend void strcpy(String&,String&);
	friend void strncpy(String&,String&,int);
	friend int strcmp(String&,String&);
	friend int strncmp(String&,String&,int);
	friend void strcat(String&,String&);
	friend void strncat(String&,String&,int);
	friend void strrev(String&);
	friend void strupr(String&);
	friend void strlwr(String&);
	friend char* strchr(String&,char);
	friend char* strrchr(String&,char);
	friend char* strstr(String&,const char*);
	friend int strlen(String&);
};

//////////////// insertion operator << ////////

ostream& operator<<(ostream& out,const String& obj)
{
	out<<obj.a;
	return out;
}

// extraction operator >> ////////////////

istream& operator>>(istream& in,String& obj)
{
	char temp[100];

	in.width(100);
	in>>temp;

	if(in)
	{
		int i;
		for(i=0;temp[i]!='\0';i++);

		char *ptr=new char[i+1];

		for(i=0;temp[i]!='\0';i++)
			ptr[i]=temp[i];

		ptr[i]='\0';

		delete[] obj.a;
		obj.a=ptr;
	}

	return in;
}

/// strcpy ////////////////////

void strcpy(String &s2,String &s1)
{
	if(&s2==&s1)
		return;

	int i;
	for(i=0;s1.a[i]!='\0';i++);

	char *temp=new char[i+1];

	for(i=0;s1.a[i]!='\0';i++)
		temp[i]=s1.a[i];

	temp[i]='\0';

	delete[] s2.a;
	s2.a=temp;
}

//////////////////// strncpy //////

void strncpy(String &s2,String &s1,int n)
{
	if(n<=0)
	{
		delete[] s2.a;
		s2.a=new char[1];
		s2.a[0]='\0';
		return;
	}

	int i;
	char *temp=new char[n+1];

	for(i=0;i<n && s1.a[i]!='\0';i++)
		temp[i]=s1.a[i];

	for(;i<n;i++)
		temp[i]='\0';

	temp[n]='\0';

	delete[] s2.a;
	s2.a=temp;
}

//////////// strcmp //////////////

int strcmp(String &s2,String &s1)
{
	int i;

	for(i=0;s2.a[i]!='\0' && s1.a[i]!='\0';i++)
	{
		if(s2.a[i]!=s1.a[i])
			return s2.a[i]-s1.a[i];
	}

	return s2.a[i]-s1.a[i];
}

/////////////// strncmp //////////////

int strncmp(String &s2,String &s1,int n)
{
	int i;

	for(i=0;i<n;i++)
	{
		if(s2.a[i]!=s1.a[i])
			return s2.a[i]-s1.a[i];

		if(s2.a[i]=='\0')
			return 0;
	}

	return 0;
}

//////////////////// strcat ////////////////////

void strcat(String &s2,String &s1)
{
	int i,j;

	for(i=0;s2.a[i]!='\0';i++);
	for(j=0;s1.a[j]!='\0';j++);

	char *temp=new char[i+j+1];

	for(j=0;s2.a[j]!='\0';j++)
		temp[j]=s2.a[j];

	for(int k=0;s1.a[k]!='\0';k++,j++)
		temp[j]=s1.a[k];

	temp[j]='\0';

	delete[] s2.a;
	s2.a=temp;
}

//////////////////// strncat ////////////////////

void strncat(String &s2,String &s1,int n)
{
	int i,j,k;

	for(i=0;s2.a[i]!='\0';i++);

	for(k=0;k<n && s1.a[k]!='\0';k++);

	char *temp=new char[i+k+1];

	for(j=0;j<i;j++)
		temp[j]=s2.a[j];

	for(k=0;k<n && s1.a[k]!='\0';k++,j++)
		temp[j]=s1.a[k];

	temp[j]='\0';

	delete[] s2.a;
	s2.a=temp;
}

//////////////////// strrev ////////////////////

void strrev(String &s1)
{
	int i,j;
	char temp;

	for(i=0;s1.a[i]!='\0';i++);

	for(j=0;j<i/2;j++)
	{
		temp=s1.a[j];
		s1.a[j]=s1.a[i-j-1];
		s1.a[i-j-1]=temp;
	}
}

//////////////////// strupr ////////////////////

void strupr(String &s1)
{
	int i;

	for(i=0;s1.a[i]!='\0';i++)
	{
		if(s1.a[i]>='a' && s1.a[i]<='z')
			s1.a[i]=s1.a[i]-32;
	}
}

//////////////////// strlwr ////////////////////

void strlwr(String &s1)
{
	int i;

	for(i=0;s1.a[i]!='\0';i++)
	{
		if(s1.a[i]>='A' && s1.a[i]<='Z')
			s1.a[i]=s1.a[i]+32;
	}
}

//////////////////// strchr ////////////////////

char* strchr(String &s1,char ch)
{
	int i;

	for(i=0;s1.a[i]!='\0';i++)
	{
		if(s1.a[i]==ch)
			return &s1.a[i];
	}

	if(ch=='\0')
		return &s1.a[i];

	return NULL;
}

//////////////////// strrchr ////////////////////

char* strrchr(String &s1,char ch)
{
	int i;
	char *p=NULL;

	for(i=0;s1.a[i]!='\0';i++)
	{
		if(s1.a[i]==ch)
			p=&s1.a[i];
	}

	if(ch=='\0')
		return &s1.a[i];

	return p;
}

//////////////////// strstr ////////////////////

char* strstr(String &s1,const char *p)
{
	int i,j;

	if(p[0]=='\0')
		return s1.a;

	for(i=0;s1.a[i]!='\0';i++)
	{
		for(j=0;p[j]!='\0' && s1.a[i+j]!='\0';j++)
		{
			if(s1.a[i+j]!=p[j])
				break;
		}

		if(p[j]=='\0')
			return &s1.a[i];
	}

	return NULL;
}

//////////////////// strlen ////////////////////

int strlen(String &s1)
{
	int i;

	for(i=0;s1.a[i]!='\0';i++);

	return i;
}

//////////////////// main ////////////////////

int main()
{
	String a,b,c,d;
String s1;
	String s2("hello");
String s3("world");
	cout<<"Default String: "<<s1<<endl;
	cout<<"Parameterized String: "<<s2<<endl;
	String s4(s2);
cout<<"Copy Constructor: "<<s4<<endl;
a=s3;
	cout<<"Assignment: "<<a<<endl;
	c=s2+s3;
cout<<"Addition: "<<c<<endl;
	cout<<"Character at index 1: "<<s2[1]<<endl;
cout<<"Enter a string: ";
	cin>>b;
	cout<<"Entered String: "<<b<<endl;
cout<<"\nComparison Operators\n";
cout<<"== : "<<(s2==s3)<<endl;
	cout<<"!= : "<<(s2!=s3)<<endl;
	cout<<">  : "<<(s2>s3)<<endl;
cout<<"<  : "<<(s2<s3)<<endl;
cout<<">= : "<<(s2>=s3)<<endl;
	cout<<"<= : "<<(s2<=s3)<<endl;
strcpy(d,s2);
	cout<<"\nstrcpy: "<<d<<endl;
strncpy(d,s3,3);
	cout<<"strncpy: "<<d<<endl;
cout<<"strcmp: "<<strcmp(s2,s3)<<endl;
	cout<<"strncmp: "<<strncmp(s2,s3,2)<<endl;
strcpy(d,s2);
strcat(d,s3);
cout<<"strcat: "<<d<<endl;
	strcpy(d,s2);
strncat(d,s3,3);
cout<<"strncat: "<<d<<endl;
	strcpy(d,s2);
strrev(d);
	cout<<"strrev: "<<d<<endl;
	strcpy(d,s2);
strupr(d);
	cout<<"strupr: "<<d<<endl;
	strlwr(d);
cout<<"strlwr: "<<d<<endl;
strcpy(d,s2);
	cout<<"strchr: "<<strchr(d,'l')<<endl;
	cout<<"strrchr: "<<strrchr(d,'l')<<endl;
cout<<"strstr: "<<strstr(d,"ll")<<endl;
	cout<<"strlen: "<<strlen(d)<<endl;

	return 0;
}

