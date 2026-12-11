.data
age: .string "hello world"
end:
.text
get_age: 
        la t1, age
        li t2, -1
        mul t1,t1,t2
        la t2,end
        add t1,t1,t2