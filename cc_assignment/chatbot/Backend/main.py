from fastapi import FastAPI
from pydantic import BaseModel
import random
from fastapi.middleware.cors import CORSMiddleware


app = FastAPI()

origins = [
    "http://localhost:3000",
    "http://127.0.0.1:3000",
    "http://127.0.0.1:5500",
    # Add other trusted origins for production, e.g.:
    # "https://www.your-frontend-app.com",
]
app.add_middleware(
    CORSMiddleware,
    allow_origins=origins,
    allow_credentials=True,  # Allow cookies/authorization headers
    allow_methods=["*"],     # Allow all methods (GET, POST, PUT, etc.)
    allow_headers=["*"],     # Allow all headers
)

class ChatBody(BaseModel):
    question: str


@app.post('/chat')
async def answer(body: ChatBody):
    question = body.question
    print(question)
    
    itineraries = [
"Manali Trip: Day 1 - Explore Old Manali and cafes. Day 2 - Visit Solang Valley for paragliding and ATV rides. Day 3 - Trip to Rohtang Pass for snow activities.",
"Goa Trip: Day 1 - Relax at Baga Beach and enjoy beach shacks. Day 2 - Visit Fort Aguada and try water sports at Calangute Beach. Day 3 - Explore Old Goa churches and night markets.",
"Jaipur Trip: Day 1 - Visit Amber Fort and palace tour. Day 2 - See Hawa Mahal and shop at Johari Bazaar. Day 3 - Explore City Palace and enjoy Rajasthani dinner.",
"Jim Corbett Trip: Day 1 - Arrival and nature walk. Day 2 - Morning jungle safari and bird watching. Day 3 - Relax by the river and visit nearby villages.",
"Tokyo Trip: Day 1 - Visit Shibuya Crossing and sushi dinner. Day 2 - Explore Senso-ji temple and Asakusa area. Day 3 - Shopping and anime stores in Akihabara.",
"Paris Trip: Day 1 - Visit Eiffel Tower and walk along the Seine. Day 2 - Explore the Louvre Museum and cafes. Day 3 - Visit Montmartre and enjoy street artists."
]
    res = random.choice(itineraries)
    
    return {"message": res}
    