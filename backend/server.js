const fastify = require('fastify')({logger:true});
const { Pool } = require('pg');
const pool = new Pool({connectionString: process.env.DATABASE_URL});
fastify.post('/auth/register', async (req, reply) => {
  const {username,password} = req.body;
  const hash = await require('bcrypt').hash(password,10);
  const r = await pool.query('INSERT INTO users(username,password_hash) VALUES($1,$2) RETURNING id',[username,hash]);
  return {playerId:r.rows[0].id};
});
fastify.post('/auth/login', async (req, reply) => {
  const {username,password} = req.body;
  const r = await pool.query('SELECT id,password_hash FROM users WHERE username=$1',[username]);
  if(!r.rows.length) return reply.code(401).send({error:'invalid'});
  const ok = await require('bcrypt').compare(password,r.rows[0].password_hash);
  if(!ok) return reply.code(401).send({error:'invalid'});
  const token = require('jsonwebtoken').sign({playerId:r.rows[0].id},process.env.JWT_SECRET,{expiresIn:'7d'});
  return {token,playerId:r.rows[0].id};
});
fastify.get('/player/:id', async (req,reply) => {
  const r = await pool.query('SELECT id,username,money,health FROM players WHERE id=$1',[req.params.id]);
  return r.rows[0]||reply.code(404).send({error:'not found'});
});
fastify.listen({port:process.env.PORT||3000,host:'0.0.0.0'});