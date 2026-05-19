const chatbox = document.getElementById("chatbox")

function addMessage(text, className){
    const msg = document.createElement("div")
    msg.classList.add("message", className)
    msg.innerText = text
    chatbox.appendChild(msg)

    chatbox.scrollTop = chatbox.scrollHeight
}

async function sendMessage(){

    const input = document.getElementById("userInput")
    const userText = input.value

    if(userText.trim() === "") return

    addMessage(userText, "user")
    input.value = ""

    try{
        console.log(userText)
        const response = await fetch("http://127.0.0.1:8000/chat",{
            method:"POST",
            headers:{
                "Content-Type":"application/json"
            },
            body:JSON.stringify({question:userText})
        })

        const data = await response.json()

        addMessage(data.message, "bot")

    }catch(error){
        addMessage("Error connecting to server", "bot")
    }

}