from fastapi import FastAPI
from pydantic import BaseModel
from typing import Optional
from rdkit import Chem
import pypdf

app = FastAPI()


class ChatInput(BaseModel):
    prompt: str
    max_tokens: int = 512
    image_url: Optional[str] = None


@app.get("/health")
async def health():
    return {"ok": True}


@app.post("/api/chat")
async def chat(inp: ChatInput):
    return {"reply": inp.prompt}
