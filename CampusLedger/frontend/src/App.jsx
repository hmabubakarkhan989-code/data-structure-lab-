import { useEffect, useMemo, useState } from 'react';
import { LayoutDashboard, Users, Network, GitBranch, Database, Settings, Search, Bell, Plus, ArrowUpRight, ArrowDownRight, MoreHorizontal, GraduationCap, Activity, Clock3, Layers3, ChevronDown, Menu, X, Download, SlidersHorizontal, Eye, Pencil, Trash2 } from 'lucide-react';
import { AreaChart, Area, XAxis, YAxis, Tooltip, ResponsiveContainer, BarChart, Bar, CartesianGrid } from 'recharts';



const nav = [{label:'OVERVIEW',items:[['Dashboard',LayoutDashboard],['Students',Users]]},{label:'DATA STRUCTURES',items:[['DSA Visualizer',Network],['Relationships',GitBranch],['Data Explorer',Database]]}];

function App(){
  const [page,setPage]=useState('Dashboard'); const [students,setStudents]=useState([]); const [connected,setConnected]=useState(false); const [notice,setNotice]=useState('Connecting to the C++ engine…');
  const refreshStudents=async()=>{const r=await fetch('/api/students');const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message||'Could not load records');setStudents(j.students||[]);};
  useEffect(()=>{refreshStudents().then(()=>{setConnected(true);setNotice('Connected to C++17 engine');}).catch(e=>{setConnected(false);setNotice(e.message);});},[]); const [query,setQuery]=useState(''); const [modal,setModal]=useState(false); const [editingId,setEditingId]=useState(null); const [mobile,setMobile]=useState(false); const [form,setForm]=useState({id:'',name:'',department:'',semester:1,cgpa:''});
  const filtered=useMemo(()=>students.filter(s=>`${s.id} ${s.name} ${s.department}`.toLowerCase().includes(query.toLowerCase())),[students,query]);
  const addStudent=async(e)=>{e.preventDefault(); if(!form.id||!form.name||!form.department)return;try{const r=await fetch(editingId?`/api/students/${editingId}`:'/api/students',{method:editingId?'PUT':'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(form)});const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message);await refreshStudents();setNotice(j.message);setForm({id:'',name:'',department:'',semester:1,cgpa:''});setEditingId(null);setModal(false);setPage('Students');}catch(err){setNotice(err.message);}};
  const deleteStudent=async(id)=>{if(!confirm(`Delete student #${id}?`))return;try{const r=await fetch(`/api/students/${id}`,{method:'DELETE'});const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message);setStudents(j.students||[]);setNotice(j.message);}catch(err){setNotice(err.message);}};
  const undo=async()=>{try{const r=await fetch('/api/undo',{method:'POST'});const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message);setStudents(j.students||[]);setNotice(j.message);}catch(err){setNotice(err.message);}};
  return <div className="app-shell">
    <aside className={`sidebar ${mobile?'sidebar-open':''}`}>
      <div className="brand"><div className="brand-mark"><Layers3 size={21}/></div><div><b>CampusLedger<span>.</span></b><small>STUDENT RECORDS & DSA SYSTEM</small></div><button className="mobile-close" onClick={()=>setMobile(false)}><X/></button></div>
      <div className="workspace"><div className="workspace-icon">CC</div><div><b>Academic Workspace</b><small>Local environment</small></div><ChevronDown size={15}/></div>
      {nav.map(group=><div className="nav-group" key={group.label}><p>{group.label}</p>{group.items.map(([label,Icon])=><button key={label} className={`nav-link ${page===label?'active':''}`} onClick={()=>{setPage(label);setMobile(false)}}><Icon size={18}/><span>{label}</span>{label==='Students'&&<em>{students.length}</em>}</button>)}</div>)}
      <div className="sidebar-bottom"><div className="engine-status"><span className="pulse"/><div><b>Engine status</b><small>{connected?'C++17 engine online':'Connecting…'}</small></div></div><button className="nav-link"><Settings size={18}/><span>Settings</span></button><div className="profile"><div className="avatar">HM</div><div><b>Hafiz Muhammad Abubakar</b><small>Hafiz Muhammad Abubakaristrator</small></div><MoreHorizontal size={18}/></div></div>
    </aside>
    {mobile&&<div className="scrim" onClick={()=>setMobile(false)}/>}
    <main className="main-area"><header className="topbar"><div className="crumb"><button className="mobile-menu" onClick={()=>setMobile(true)}><Menu/></button><span>Workspace</span><b>/</b><strong>{page}</strong></div><div className="top-actions"><div className="system-pill"><span className="pulse"/> {connected?'C++ engine connected':'Connecting engine'}</div><button className="icon-btn"><Bell size={18}/><i/></button><div className="top-avatar">HM</div></div></header>
      <div className="page-wrap"><div className="page-heading"><div><div className="eyebrow">CAMPUSCORE · STUDENT MANAGEMENT</div><h1>{page==='Dashboard'?'Welcome, Hafiz Muhammad Abubakar':page}</h1><p>{page==='Dashboard'?'Here’s what is happening across your student database today.':'Manage your records and explore the data structures powering CampusLedger.'}</p></div><div className="heading-actions"><button className="btn-secondary" onClick={undo}>Undo last change</button><button className="btn-secondary" onClick={()=>setPage('DSA Visualizer')}><Network size={16}/> Explore DSA</button><button className="btn-primary" onClick={()=>{setEditingId(null);setForm({id:'',name:'',department:'',semester:1,cgpa:''});setModal(true);}}><Plus size={17}/> Add student</button></div></div>
      {page==='Dashboard'?<Dashboard students={students} setPage={setPage} connected={connected}/>:page==='Students'?<section className="panel students-panel"><div className="panel-head"><div><h2>All students</h2><p>Manage and review student records</p></div><div className="table-actions"><div className="searchbox"><Search size={16}/><input placeholder="Search by name, ID or department..." value={query} onChange={e=>setQuery(e.target.value)}/></div></div></div><StudentTable students={filtered} onDelete={deleteStudent} onEdit={student=>{setEditingId(student.id);setForm({...student,id:String(student.id),semester:String(student.semester),cgpa:String(student.cgpa)});setModal(true);}}/></section>:page==='DSA Visualizer'?<Visualizer students={students}/>:page==='Relationships'?<Relationships/>:<Explorer students={students}/>}
      <footer><span>© 2026 CampusLedger</span><span><i className="pulse"/> {notice}</span></footer></div>
    </main>
    {modal&&<div className="modal-backdrop" onClick={()=>setModal(false)}><form className="modal" onSubmit={addStudent} onClick={e=>e.stopPropagation()}><div className="modal-head"><div><h2>{editingId?'Update student':'Add new student'}</h2><p>Enter the student's academic details.</p></div><button type="button" className="icon-btn" onClick={()=>setModal(false)}><X/></button></div><div className="form-grid"><label>Student ID<input type="number" required disabled={!!editingId} value={form.id} onChange={e=>setForm({...form,id:e.target.value})} placeholder="e.g. 1007"/></label><label>Full name<input required value={form.name} onChange={e=>setForm({...form,name:e.target.value})} placeholder="Student name"/></label><label className="wide">Department<input required value={form.department} onChange={e=>setForm({...form,department:e.target.value})} placeholder="e.g. Artificial Intelligence"/></label><label>Semester<input type="number" min="1" max="12" required value={form.semester} onChange={e=>setForm({...form,semester:e.target.value})}/></label><label>CGPA<input type="number" min="0" max="4" step="0.01" required value={form.cgpa} onChange={e=>setForm({...form,cgpa:e.target.value})} placeholder="0.00 - 4.00"/></label></div><div className="modal-actions"><button type="button" className="btn-secondary" onClick={()=>setModal(false)}>Cancel</button><button className="btn-primary"><Plus size={16}/> {editingId?'Save changes':'Create student'}</button></div></form></div>}
  </div>
}
function Dashboard({students,setPage,connected}){const avg=students.length?students.reduce((a,s)=>a+s.cgpa,0)/students.length:0;const trend=students.slice(0,8).map(s=>({student:s.name.split(' ')[0],cgpa:Number(s.cgpa)}));const deptCounts=Object.entries(students.reduce((a,s)=>{a[s.department]=(a[s.department]||0)+1;return a;},{})).map(([name,count])=>({name,count}));return <>
  <div className="stat-grid"><Stat icon={Users} label="Total students" value={students.length.toString().padStart(2,'0')} change="C++ database records"/><Stat icon={GraduationCap} label="Average CGPA" value={avg.toFixed(2)} change="Across all records"/><Stat icon={Layers3} label="Departments" value={new Set(students.map(s=>s.department)).size.toString().padStart(2,'0')} change="Academic programs"/><Stat icon={Activity} label="DSA modules" value="11" change="Interactive DSA modules"/></div>
  <div className="content-grid"><section className="panel chart-panel"><div className="panel-head"><div><h2>Student CGPA overview</h2><p>Academic performance across current records</p></div><button className="select-btn">This year <ChevronDown size={14}/></button></div><div className="chart-legend"><span/><b>CGPA by student</b><small>Scale: 0–4.00</small></div><div className="chart-area"><ResponsiveContainer width="100%" height="100%"><AreaChart data={trend} margin={{top:10,right:8,left:-24,bottom:0}}><defs><linearGradient id="fill" x1="0" y1="0" x2="0" y2="1"><stop offset="0%" stopColor="#5b8cff" stopOpacity={.28}/><stop offset="95%" stopColor="#5b8cff" stopOpacity={0}/></linearGradient></defs><CartesianGrid stroke="#202b3d" vertical={false}/><XAxis dataKey="student" axisLine={false} tickLine={false} tick={{fill:'#718096',fontSize:12}} dy={10}/><YAxis axisLine={false} tickLine={false} tick={{fill:'#718096',fontSize:12}}/><Tooltip contentStyle={{background:'#111c2c',border:'1px solid #26364d',borderRadius:10,color:'#e9effa'}}/><Area type="monotone" dataKey="cgpa" stroke="#6c9aff" strokeWidth={2.5} fill="url(#fill)"/></AreaChart></ResponsiveContainer></div></section>
  <section className="panel department-panel"><div className="panel-head"><div><h2>By department</h2><p>Student distribution</p></div><button className="more-btn"><MoreHorizontal/></button></div><div className="department-list">{deptCounts.map((d,i)=><div className="department-row" key={d.name}><div className={`dept-icon dept-${i}`}>{d.name.slice(0,1)}</div><div className="dept-info"><div><b>{d.name}</b><span>{d.count} students</span></div><div className="progress"><i style={{width:`${(d.count/Math.max(1,students.length))*100}%`}}/></div></div></div>)}</div></section></div>
  <section className="panel recent-panel"><div className="panel-head"><div><h2>Recent student records</h2><p>Latest entries in your database</p></div><button className="text-action" onClick={()=>setPage('Students')}>View all students <ArrowUpRight size={15}/></button></div><StudentTable students={students.slice(0,5)} compact/></section>
  <div className="bottom-grid"><section className="panel quick-panel"><div className="panel-head"><div><h2>Quick actions</h2><p>Common workspace operations</p></div></div><div className="quick-actions"><button onClick={()=>setPage('Students')}><span className="quick-icon blue"><Users/></span><b>Manage students</b><small>View and update records</small><ArrowUpRight/></button><button onClick={()=>setPage('DSA Visualizer')}><span className="quick-icon purple"><Network/></span><b>Explore structures</b><small>Visualize DSA concepts</small><ArrowUpRight/></button><button onClick={()=>setPage('Relationships')}><span className="quick-icon teal"><GitBranch/></span><b>Graph relationships</b><small>Explore BFS and DFS</small><ArrowUpRight/></button></div></section><section className="panel activity-panel"><div className="panel-head"><div><h2>System activity</h2><p>Workspace health</p></div><span className="healthy">{connected?'Connected':'Offline'}</span></div><div className="activity-item"><span className="activity-dot green"/><div><b>Data workspace ready</b><small>React dashboard initialized</small></div><time>Now</time></div><div className="activity-item"><span className="activity-dot blue-dot"/><div><b>DSA modules detected</b><small>Custom C++17 DSA engine compiled and running</small></div><time>Ready</time></div><div className="activity-item"><span className="activity-dot orange"/><div><b>API connection</b><small>Pending backend integration</small></div><time>Next</time></div></section></div>
  </>}
function Stat({icon:Icon,label,value,change}){return <div className="stat-card"><div className="stat-top"><span>{label}</span><div className="stat-icon"><Icon size={18}/></div></div><div className="stat-value">{value}</div><div className="stat-change"><span className="muted-change">{change}</span></div></div>}
function StudentTable({students,onDelete,onEdit,compact=false}){return <div className="table-scroll"><table><thead><tr><th>STUDENT</th><th>STUDENT ID</th><th>DEPARTMENT</th><th>SEMESTER</th><th>CGPA</th>{!compact&&<th>STATUS</th>}{!compact&&<th></th>}</tr></thead><tbody>{students.length?students.map((s,i)=><tr key={s.id}><td><div className="student-cell"><div className={`student-avatar av-${i%5}`}>{s.name.split(' ').map(x=>x[0]).join('').slice(0,2)}</div><b>{s.name}</b></div></td><td className="id-cell">#{s.id}</td><td>{s.department}</td><td>Semester {s.semester}</td><td><b className="cgpa">{Number(s.cgpa).toFixed(2)}</b></td>{!compact&&<td><span className="status"><i/> Active</span></td>}{!compact&&<td><div className="row-actions"><button title="Edit" onClick={()=>onEdit?.(s)}><Pencil size={15}/></button>{onDelete&&<button title="Delete" onClick={()=>onDelete(s.id)}><Trash2 size={15}/></button>}</div></td>}</tr>):<tr><td colSpan="7" className="empty">No matching student records.</td></tr>}</tbody></table></div>}
function Visualizer({students}){
  const kinds=['Stack','Queue','Circular Queue','Linked List','Doubly Linked List','Hash Table','BST','AVL Tree','Min Heap','Max Heap','Graph'];
  const [kind,setKind]=useState('Stack');
  const [items,setItems]=useState(['1001','1002','1003']);
  const [value,setValue]=useState('1004');
  const [message,setMessage]=useState('Enter a value and perform an operation.');
  const [hashValues,setHashValues]=useState(()=>students.slice(0,8).map(s=>({id:Number(s.id),name:s.name})));
  const [graphEdges,setGraphEdges]=useState([]),[firstId,setFirstId]=useState(''),[secondId,setSecondId]=useState(''),[startId,setStartId]=useState(''),[traversal,setTraversal]=useState([]),[distances,setDistances]=useState([]),[edgeWeight,setEdgeWeight]=useState('1');
  const [graphMessage,setGraphMessage]=useState('Add a connection between two existing students.');
  const [capacity,setCapacity]=useState(6);
  const numeric=Number(value);
  const isNumeric=Number.isInteger(numeric)&&value.trim()!=='';
  const reset=()=>{
    setItems([]);
    if(kind==='Hash Table')setHashValues([]);
    setMessage(`${kind} cleared.`);
  };
  const insert=()=>{
    if(!value.trim()){setMessage('Please enter a value first.');return;}
    if(kind==='Hash Table'){
      if(!isNumeric){setMessage('Hash table keys must be numeric student IDs.');return;}
      if(hashValues.some(x=>x.id===numeric)){setMessage('That key already exists.');return;}
      setHashValues(v=>[...v,{id:numeric,name:'New student'}]);setMessage(`Inserted ${numeric} into bucket ${((numeric%7)+7)%7}.`);
    }else if(kind==='BST'||kind==='AVL Tree'||kind==='Min Heap'||kind==='Max Heap'){
      if(!isNumeric){setMessage('Enter a valid number.');return;}
      if(items.includes(String(numeric))){setMessage('Duplicate values are not inserted.');return;}
      setItems(v=>kind==='Min Heap'?heapPush(v.map(Number),numeric,true).map(String):kind==='Max Heap'?heapPush(v.map(Number),numeric,false).map(String):[...v,String(numeric)]);
      setMessage(`Inserted ${numeric} into ${kind}.`);
    }else{
      if(kind==='Circular Queue'&&items.length>=capacity){setMessage('Circular queue is full. Dequeue an item first.');return;}
      setItems(v=>[...v,value.trim()]);setMessage(`Inserted ${value.trim()} into ${kind}.`);
    }
    setValue('');
  };
  const remove=()=>{
    if(kind==='Hash Table'){
      if(!isNumeric){setMessage('Enter the numeric key you want to remove.');return;}
      if(!hashValues.some(x=>x.id===numeric)){setMessage('Key not found.');return;}
      setHashValues(v=>v.filter(x=>x.id!==numeric));setMessage(`Removed key ${numeric}.`);return;
    }
    if(!items.length){setMessage(`${kind} is empty.`);return;}
    if(kind==='Stack')setItems(v=>v.slice(0,-1));
    else if(kind==='Queue'||kind==='Circular Queue'||kind==='Linked List'||kind==='Doubly Linked List')setItems(v=>v.slice(1));
    else if(kind==='Min Heap'||kind==='Max Heap')setItems(v=>heapPop(v.map(Number),kind==='Min Heap').map(String));
    else{
      if((kind==='BST'||kind==='AVL Tree')&&(!isNumeric||!items.includes(String(numeric)))){setMessage('Enter an existing numeric value to remove.');return;}
      const target=(kind==='BST'||kind==='AVL Tree')?String(numeric):items[items.length-1];
      setItems(v=>v.filter(x=>x!==target));setMessage(`Removed ${target} from ${kind}.`);
    }
    if(['Stack','Queue','Circular Queue','Linked List','Doubly Linked List','Min Heap','Max Heap'].includes(kind))setMessage(kind==='Stack'?'Popped the top element.':kind==='Queue'||kind==='Circular Queue'?'Dequeued the front element.':kind.includes('Heap')?'Removed the root and restored heap order.':'Removed the first node.');
  };
  const search=()=>{
    if(kind==='Hash Table'){setMessage(isNumeric&&hashValues.some(x=>x.id===numeric)?`Found ${numeric} in bucket ${((numeric%7)+7)%7}.`:'Key not found in hash table.');return;}
    setMessage(items.includes(value.trim())?`${value} found in ${kind}.`:`${value} not found in ${kind}.`);
  };
  const addEdge=async(weighted=false)=>{
    if(!firstId||!secondId){setGraphMessage('Choose both student IDs.');return;}
    if(firstId===secondId){setGraphMessage('Choose two different students.');return;}
    if(weighted&&(!Number.isInteger(Number(edgeWeight))||Number(edgeWeight)<0)){setGraphMessage('Enter a whole-number, non-negative edge weight.');return;}
    try{const r=await fetch(weighted?'/api/weighted-relationships':'/api/relationships',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(weighted?{firstId:Number(firstId),secondId:Number(secondId),weight:Number(edgeWeight)}:{firstId:Number(firstId),secondId:Number(secondId)})});const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message);setGraphEdges(v=>{const exists=v.some(e=>(e.a===Number(firstId)&&e.b===Number(secondId))||(e.a===Number(secondId)&&e.b===Number(firstId)));if(!exists)return [...v,{a:Number(firstId),b:Number(secondId),weight:weighted?Number(edgeWeight):1}];return weighted?v.map(e=>((e.a===Number(firstId)&&e.b===Number(secondId))||(e.a===Number(secondId)&&e.b===Number(firstId)))?{...e,weight:Number(edgeWeight)}:e):v;});setGraphMessage(j.message);setTraversal([]);setDistances([]);}catch(e){setGraphMessage(e.message);}
  };
  const runGraph=async(mode)=>{
    if(!startId){setGraphMessage('Choose a starting student first.');return;}
    try{const r=await fetch(`/api/relationships/${startId}/${mode}`);const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message);setTraversal(j.data||[]);setDistances([]);setGraphMessage(`${mode} traversal completed from ${startId}.`);}catch(e){setGraphMessage(e.message);}
  };
  const runDijkstra=async()=>{
    if(!startId){setGraphMessage('Choose a starting student first.');return;}
    try{const r=await fetch(`/api/relationships/${startId}/dijkstra`);const j=await r.json();if(!r.ok||!j.ok)throw new Error(j.message);setDistances(j.data||[]);setTraversal([]);setGraphMessage('Dijkstra completed. -1 means unreachable.');}catch(e){setGraphMessage(e.message);}
  };
  const isLinear=['Stack','Queue','Circular Queue','Linked List','Doubly Linked List'].includes(kind);
  const isTree=['BST','AVL Tree'].includes(kind);
  const isHeap=kind==='Min Heap'||kind==='Max Heap';
  return <section className="panel visualizer-panel"><div className="panel-head"><div><h2>Data structure playground</h2><p>Perform operations and see how each data structure changes.</p></div><span className="preview-tag">INTERACTIVE DSA LAB</span></div>
    <div className="tabs">{kinds.map(x=><button className={kind===x?'tab-active':''} onClick={()=>{setKind(x);setMessage(`Ready to use ${x}.`);if(x==='AVL Tree')setItems(['30','20','40','10','25','35','50']);else if(x==='BST')setItems(['50','35','25','10','40','20','30']);else if(x==='Min Heap')setItems(['8','12','15','20','25']);else if(x==='Max Heap')setItems(['25','20','15','12','8']);else if(x==='Stack'||x==='Queue')setItems(['1001','1002','1003']);else if(x==='Circular Queue'||x==='Linked List'||x==='Doubly Linked List')setItems(['101','105','108','112']);}} key={x}>{x}</button>)}</div>
    <div className="visual-stage"><div className="stage-label"><span className="pulse"/> {kind.toUpperCase()} STRUCTURE <small>{kind==='Stack'?'LIFO':kind==='Queue'||kind==='Circular Queue'?'FIFO':kind==='BST'||kind==='AVL Tree'?'LEFT < ROOT < RIGHT':kind==='Graph'?'VERTICES + EDGES':kind==='Min Heap'?'PARENT ≤ CHILD':'HASH(ID) = ID % 7'}</small></div>
      {kind==='Graph'&&<div style={{padding:16}}><GraphView students={students} edges={graphEdges} traversal={traversal}/><div className="note">{graphMessage}</div><div className="operation-bar" style={{marginTop:12}}><label>FROM <select value={firstId} onChange={e=>setFirstId(e.target.value)}><option value="">Select student</option>{students.map(s=><option key={s.id} value={s.id}>{s.id} — {s.name}</option>)}</select></label><label>TO <select value={secondId} onChange={e=>setSecondId(e.target.value)}><option value="">Select student</option>{students.map(s=><option key={s.id} value={s.id}>{s.id} — {s.name}</option>)}</select></label><button className="btn-primary" onClick={()=>addEdge(false)}>Add edge</button><input aria-label="Weight" type="number" min="0" step="1" value={edgeWeight} onChange={e=>setEdgeWeight(e.target.value)} style={{maxWidth:85}}/><button className="btn-secondary" onClick={()=>addEdge(true)}>Add weighted edge</button></div><div className="operation-bar"><label>START NODE <select value={startId} onChange={e=>setStartId(e.target.value)}><option value="">Select starting student</option>{students.map(s=><option key={s.id} value={s.id}>{s.id} — {s.name}</option>)}</select></label><button className="btn-secondary" onClick={()=>runGraph('BFS')}>Run BFS</button><button className="btn-secondary" onClick={()=>runGraph('DFS')}>Run DFS</button><button className="btn-secondary" onClick={runDijkstra}>Dijkstra</button><button className="btn-secondary" onClick={()=>{setGraphEdges([]);setTraversal([]);setDistances([]);setGraphMessage('Displayed graph results cleared. Backend graph connections remain for this server session.');}}>Clear visualization</button></div>{traversal.length>0&&<p className="note">Traversal order: {traversal.join(' → ')}</p>}{distances.length>0&&<p className="note">Dijkstra distances from {startId}: {distances.map((d,i)=>`${students[i]?.id??`vertex ${i}`}: ${d<0?'unreachable':d}`).join(' | ')}</p>}</div>}
      {isLinear&&<div style={{padding:20}}><div className="blocks">{items.map((x,i)=><div className="data-block" key={`${x}-${i}`}><small>{kind==='Stack'?(i===items.length-1?'TOP':i===0?'BOTTOM':''):kind==='Queue'||kind==='Circular Queue'?(i===0?'FRONT':i===items.length-1?'REAR':''):kind==='Doubly Linked List'?'PREV ↔ NEXT':'NODE'}</small>{x}</div>)}{!items.length&&<span className="empty-structure">Structure is empty</span>}</div>{kind==='Circular Queue'&&<p className="note">Capacity: {capacity}. Front and rear wrap around as elements are enqueued and dequeued.</p>}{kind==='Linked List'&&<p className="note">Each node stores a value and a pointer to the next node.</p>}{kind==='Doubly Linked List'&&<p className="note">Each node links to both its previous and next node.</p>}{kind==='Stack'&&<p className="note">Last In, First Out: insertion and removal happen at the TOP.</p>}{kind==='Queue'&&<p className="note">First In, First Out: enqueue at REAR and dequeue from FRONT.</p>}</div>}
      {isTree&&<div style={{padding:20,overflowX:'auto'}}><TreeView values={items.map(Number)} balanced={kind==='AVL Tree'}/><p className="note">{kind==='AVL Tree'?'AVL tree: insertions are displayed in balanced order using the four rotation cases.':'Binary Search Tree: smaller values go left; larger values go right.'}</p></div>}
      {isHeap&&<div style={{padding:20}}><div className="blocks">{items.map((x,i)=><div className="data-block" key={`${x}-${i}`}><small>{i===0?'ROOT':`INDEX ${i}`}</small>{x}</div>)}{!items.length&&<span className="empty-structure">Heap is empty</span>}</div><p className="note">{kind==='Min Heap'?'Min heap: parent is always less than or equal to its children.':'Max heap: parent is always greater than or equal to its children.'} The root is removed first.</p></div>}
      {kind==='Hash Table'&&<div style={{padding:18}}><div style={{display:'grid',gridTemplateColumns:'repeat(7,minmax(65px,1fr))',gap:8}}>{Array.from({length:7},(_,bucket)=>{const entries=hashValues.filter(x=>((x.id%7)+7)%7===bucket);return <div key={bucket} style={{background:'#111c2c',border:'1px solid #26364d',borderRadius:10,minHeight:95,padding:8,textAlign:'center'}}><b style={{color:'#8eafff'}}>Bucket {bucket}</b><div style={{display:'grid',gap:5,marginTop:10}}>{entries.map(x=><span key={x.id} style={{background:'#263b5b',padding:'6px 3px',borderRadius:6,fontSize:12}}>{x.id}</span>)}{!entries.length&&<small style={{color:'#718096'}}>empty</small>}</div></div>})}</div><p className="note">Separate chaining: keys with the same remainder share a bucket. Insert, search and remove are supported.</p></div>}
    </div>
    {kind!=='Graph'&&<><div className="operation-bar"><div><label>{kind==='Hash Table'?'NUMERIC KEY':'VALUE'}</label><input value={value} onChange={e=>setValue(e.target.value)} placeholder="Enter a value" onKeyDown={e=>{if(e.key==='Enter')insert();}}/></div><button className="btn-primary" onClick={insert}><Plus size={16}/>{kind==='Stack'?'Push':kind==='Queue'||kind==='Circular Queue'?'Enqueue':'Insert'}</button><button className="btn-secondary" onClick={remove}><ArrowDownRight size={16}/>{kind==='Stack'?'Pop':kind==='Queue'||kind==='Circular Queue'?'Dequeue':'Remove'}</button><button className="btn-secondary" onClick={search}>Search</button><button className="btn-secondary" onClick={reset}>Clear</button>{kind==='Circular Queue'&&<label>CAPACITY <select value={capacity} onChange={e=>{setCapacity(Number(e.target.value));setItems(v=>v.slice(0,Number(e.target.value)));}}><option value="4">4</option><option value="6">6</option><option value="8">8</option><option value="10">10</option></select></label>}</div><p className="note">{message}</p></>}
    <p className="note">The playground operations update the displayed data structure. Graph BFS, DFS and Dijkstra use the C++ backend. The core C++ implementations are in include/structures.hpp.</p>
  </section>
}
function heapPush(input,value,minHeap){const a=[...input,value];let i=a.length-1;while(i>0){const p=Math.floor((i-1)/2);if(minHeap?a[p]<=a[i]:a[p]>=a[i])break;[a[p],a[i]]=[a[i],a[p]];i=p;}return a;}
function heapPop(input,minHeap){const a=[...input];if(!a.length)return a;a[0]=a[a.length-1];a.pop();let i=0;while(true){const l=i*2+1,r=l+1;let best=i;if(l<a.length&&(minHeap?a[l]<a[best]:a[l]>a[best]))best=l;if(r<a.length&&(minHeap?a[r]<a[best]:a[r]>a[best]))best=r;if(best===i)break;[a[i],a[best]]=[a[best],a[i]];i=best;}return a;}
function TreeView({values,balanced=false}){
  const build=(arr)=>{let root=null;const rotateLeft=x=>{const y=x.right;x.right=y.left;y.left=x;return y;},rotateRight=y=>{const x=y.left;y.left=x.right;x.right=y;return x;},h=n=>n?n.height:0,update=n=>{n.height=1+Math.max(h(n.left),h(n.right));},add=(n,v)=>{if(!n)return {value:v,left:null,right:null,height:1};if(v<n.value)n.left=add(n.left,v);else if(v>n.value)n.right=add(n.right,v);else return n;update(n);const b=h(n.left)-h(n.right);if(b>1&&v<n.left.value)return rotateRight(n);if(b< -1&&v>n.right.value)return rotateLeft(n);if(b>1&&v>n.left.value){n.left=rotateLeft(n.left);return rotateRight(n);}if(b< -1&&v<n.right.value){n.right=rotateRight(n.right);return rotateLeft(n);}return n;};for(const v of arr)root=balanced?add(root,v):(()=>{if(!root)return {value:v,left:null,right:null};let n=root;while(true){const side=v<n.value?'left':'right';if(!n[side]){n[side]={value:v,left:null,right:null};break;}n=n[side];}return root;})();return root;};
  const root=build(values),nodes=[],lines=[];const place=(node,depth,min,max)=>{if(!node)return;const x=(min+max)/2,y=36+depth*72;nodes.push({value:node.value,x,y});if(node.left){const cx=(min+x)/2;lines.push([x,y,cx,y+72]);place(node.left,depth+1,min,x);}if(node.right){const cx=(x+max)/2;lines.push([x,y,cx,y+72]);place(node.right,depth+1,x,max);}};if(root)place(root,0,25,775);
  return <svg viewBox="0 0 800 330" style={{width:'100%',minWidth:520,maxHeight:350}} role="img" aria-label={balanced?'AVL tree visualization':'Binary search tree visualization'}>{lines.map((l,i)=><line key={i} x1={l[0]} y1={l[1]+18} x2={l[2]} y2={l[3]-18} stroke="#536b91" strokeWidth="2"/>)}{nodes.map(n=><g key={n.value}><circle cx={n.x} cy={n.y} r="21" fill="#20395e" stroke="#83a8ff" strokeWidth="2"/><text x={n.x} y={n.y+5} textAnchor="middle" fill="#fff" fontSize="11">{n.value}</text></g>)}{!nodes.length&&<text x="400" y="160" textAnchor="middle" fill="#8798b2">Tree is empty — insert a value below.</text>}</svg>
}

function GraphView({students,edges,traversal}){
  const width=820, height=350, cx=width/2, cy=height/2, radius=Math.min(132, Math.max(55, students.length*13));
  const nodes=students.map((student,index)=>{
    const angle=(2*Math.PI*index/Math.max(students.length,1))-Math.PI/2;
    return {...student,x:cx+radius*Math.cos(angle),y:cy+radius*Math.sin(angle)};
  });
  const byId=new Map(nodes.map(node=>[Number(node.id),node]));
  const visited=new Set(traversal.map(Number));
  return <div style={{width:'100%',overflowX:'auto',background:'#0a1422',border:'1px solid #26364d',borderRadius:10}}>
    <svg viewBox={`0 0 ${width} ${height}`} role="img" aria-label="Student relationship graph" style={{display:'block',width:'100%',minWidth:520,height:'auto',minHeight:260}}>
      {edges.map((edge,index)=>{
        const a=byId.get(Number(edge.a)),b=byId.get(Number(edge.b));
        if(!a||!b)return null;
        const mx=(a.x+b.x)/2,my=(a.y+b.y)/2;
        return <g key={`${edge.a}-${edge.b}-${index}`}>
          <line x1={a.x} y1={a.y} x2={b.x} y2={b.y} stroke="#6482ad" strokeWidth="2.5" />
          <rect x={mx-15} y={my-11} width="30" height="20" rx="6" fill="#172a43" stroke="#405b80"/>
          <text x={mx} y={my+3} textAnchor="middle" fill="#d6e5ff" fontSize="11">{edge.weight}</text>
        </g>;
      })}
      {nodes.map(node=><g key={node.id}>
        <circle cx={node.x} cy={node.y} r="25" fill={visited.has(Number(node.id))?'#176b59':'#20395e'} stroke={visited.has(Number(node.id))?'#58d6ac':'#83a8ff'} strokeWidth="2.5"/>
        <text x={node.x} y={node.y+4} textAnchor="middle" fill="#fff" fontSize="10" fontWeight="600">{node.id}</text>
        <text x={node.x} y={node.y+42} textAnchor="middle" fill="#aabbd2" fontSize="10">{node.name.length>15?node.name.slice(0,14)+'…':node.name}</text>
      </g>)}
      {!nodes.length&&<text x={cx} y={cy} textAnchor="middle" fill="#9aabc2" fontSize="14">Add student records to create graph vertices.</text>}
      {!!nodes.length&&!edges.length&&<text x={cx} y={height-18} textAnchor="middle" fill="#7186a3" fontSize="11">No connections yet — choose two students and add an edge.</text>}
    </svg>
  </div>;
}

function Relationships(){return <section className="panel visualizer-panel"><div className="panel-head"><div><h2>Student relationships</h2><p>Open DSA Visualizer → Graph to add edges and run BFS / DFS.</p></div><span className="preview-tag">GRAPH MODULE</span></div><p className="note">The graph is now interactive in the DSA Visualizer tab. Select two existing student IDs to connect them, then choose a start node to run breadth-first or depth-first traversal.</p></section>}
function Explorer({students}){return <section className="panel students-panel"><div className="panel-head"><div><h2>Data explorer</h2><p>Student records returned by the C++ database engine</p></div><span className="preview-tag">{students.length} RECORDS</span></div><StudentTable students={students} compact/></section>}
export default App;
