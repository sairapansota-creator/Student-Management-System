
import streamlit as st

st.set_page_config(
    page_title="Student Management System",
    page_icon="🎓",
    layout="wide"
)

st.title("Student Management System")
st.success("Application is running successfully!")

name = st.text_input("Enter Student Name")
roll = st.number_input("Roll Number", min_value=1)
marks = st.number_input("Marks", min_value=0, max_value=100)

if st.button("Add Student"):
    if name.strip():
        st.success(f"Student {name} added successfully!")
        st.write("Roll Number:", roll)
        st.write("Marks:", marks)
    else:
        st.error("Please enter student name.")