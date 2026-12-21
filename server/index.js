// Express server: compiles and launches the C++ engine, then exposes
// simple HTTP endpoints for the React dashboard.

import express from 'express';
import cors from 'cors';
import { spawn, execFileSync } from 'node:child_process';
import { createInterface } from 'node:readline';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import fs from 'node:fs';

const here = path.dirname(fileURLToPath(import.meta.url));
const root = path.resolve(here, '..');
const isWin = process.platform === 'win32';
const binary = path.join(root, 'build', isWin ? 'campusledger-engine.exe' : 'campusledger-engine');
const compiler = process.env.CXX || 'g++';
fs.mkdirSync(path.join(root, 'build'), { recursive: true });
try {
  execFileSync(compiler, ['-std=c++17','-O2','-Wall','-Wextra','-I',path.join(root,'include'),path.join(root,'src','database.cpp'),path.join(root,'src','file_manager.cpp'),path.join(root,'src','api.cpp'),'-o',binary], {cwd:root,stdio:'inherit'});
} catch (e) {
  console.error('\nCould not compile the C++ engine. Install a C++17 compiler (MinGW-w64 on Windows), add g++ to PATH, then run start.bat again.\n');
  process.exit(1);
}
const dataDir = path.join(root,'data');
fs.mkdirSync(dataDir,{recursive:true});
const engine = spawn(binary,[path.join(dataDir,'students.txt')],{cwd:root,stdio:['pipe','pipe','inherit']});
const lines = createInterface({input:engine.stdout});
let waiting=[];
lines.on('line', line => { const next=waiting.shift(); if(next) { try { next.resolve(JSON.parse(line)); } catch { next.reject(new Error('Invalid response from C++ engine')); } } });
engine.on('exit', code => { while(waiting.length) waiting.shift().reject(new Error(`C++ engine stopped (${code})`)); });
function command(parts){return new Promise((resolve,reject)=>{waiting.push({resolve,reject});engine.stdin.write(parts.map(x=>String(x??'').replace(/[\t\r\n]/g,' ')).join('\t')+'\n');});}
const app=express(); app.use(cors()); app.use(express.json());
app.get('/api/health',(req,res)=>res.json({ok:true,engine:'C++17',status:'connected'}));
app.get('/api/students',async(req,res)=>{try{const r=await command(['LIST']);res.json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/stats',async(req,res)=>{try{res.json(await command(['STATS']));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/history',async(req,res)=>{try{res.json(await command(['HISTORY']));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.post('/api/students',async(req,res)=>{const {id,name,department,semester,cgpa}=req.body||{};if(!Number.isInteger(Number(id))||!name?.trim()||!department?.trim()||!Number.isInteger(Number(semester))||!Number.isFinite(Number(cgpa))){return res.status(400).json({ok:false,message:'Please provide valid student details.'});}try{const r=await command(['ADD',id,name.trim(),department.trim(),semester,cgpa]);res.status(r.ok?201:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.put('/api/students/:id',async(req,res)=>{const {name,department,semester,cgpa}=req.body||{};if(!name?.trim()||!department?.trim())return res.status(400).json({ok:false,message:'Name and department are required.'});try{const r=await command(['UPDATE',req.params.id,name.trim(),department.trim(),semester,cgpa]);res.status(r.ok?200:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.delete('/api/students/:id',async(req,res)=>{try{const r=await command(['DELETE',req.params.id]);res.status(r.ok?200:404).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.post('/api/undo',async(req,res)=>{try{const r=await command(['UNDO']);res.status(r.ok?200:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/search/:id',async(req,res)=>{try{res.json(await command(['SEARCH',req.params.id]));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/sort/name',async(req,res)=>{try{res.json(await command(['SORT_NAME']));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/sort/id',async(req,res)=>{try{res.json(await command(['SORT_ID']));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/benchmark/:id',async(req,res)=>{try{res.json(await command(['BENCHMARK',req.params.id]));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.post('/api/queue',async(req,res)=>{try{const r=await command(['QUEUE',req.body.id]);res.status(r.ok?200:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.post('/api/queue/process',async(req,res)=>{try{const r=await command(['PROCESS_QUEUE']);res.status(r.ok?200:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.post('/api/relationships',async(req,res)=>{try{const r=await command(['RELATE',req.body.firstId,req.body.secondId]);res.status(r.ok?200:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.post('/api/weighted-relationships',async(req,res)=>{try{const r=await command(['WRELATE',req.body.firstId,req.body.secondId,req.body.weight]);res.status(r.ok?200:400).json(r);}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/relationships/:id/dijkstra',async(req,res)=>{try{res.json(await command(['DIJKSTRA',req.params.id]));}catch(e){res.status(500).json({ok:false,message:e.message});}});
app.get('/api/relationships/:id/:mode',async(req,res)=>{try{const mode=req.params.mode.toUpperCase()==='BFS'?'BFS':'DFS';res.json(await command([mode,req.params.id]));}catch(e){res.status(500).json({ok:false,message:e.message});}});
const port=Number(process.env.PORT||5000);app.listen(port,()=>console.log(`CampusLedger API ready at http://localhost:${port} (C++ engine connected)`));
process.on('SIGINT',()=>{engine.kill();process.exit(0);});
